/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* jstr_io_readstdin() error handling: a growth reserve failure under a tight
 * address-space limit, and the EINTR retry path (read interrupted by a
 * signal without SA_RESTART). */

#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700

#include <assert.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "jstr.h"
#include "io.h"

static volatile sig_atomic_t alarm_count;

static void
on_alarm(int sig)
{
	(void)sig;
	++alarm_count;
}

int
main(void)
{
	char tmpfile[] = "/tmp/jstr_readstdin_XXXXXX";
	int fd = mkstemp(tmpfile);
	assert(fd >= 0);
	unlink(tmpfile);

	int saved_in = dup(STDIN_FILENO);
	assert(saved_in >= 0);

#if !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
	/* Initial reserve failure: exhaust every 24-byte allocation under the
	 * limit so jstr_reserve(JSTR_MIN_CAP) cannot succeed. */
	{
		enum { MAX_BLOCKS = 200000 };
		struct rlimit old, lim;
		FILE *statm = fopen("/proc/self/statm", "r");
		unsigned long pages = 0, res = 0;
		assert(statm);
		assert(fscanf(statm, "%lu %lu", &pages, &res) == 2);
		fclose(statm);
		void **blocks = malloc(MAX_BLOCKS * sizeof *blocks);
		assert(blocks);
		size_t nblocks = 0;
		assert(getrlimit(RLIMIT_AS, &old) == 0);
		lim = old;
		lim.rlim_cur = pages * (unsigned long)sysconf(_SC_PAGESIZE) + (2u << 20);
		if (old.rlim_cur == RLIM_INFINITY || lim.rlim_cur < old.rlim_cur)
			assert(setrlimit(RLIMIT_AS, &lim) == 0);
		while (nblocks < MAX_BLOCKS && (blocks[nblocks] = malloc(24)) != NULL)
			++nblocks;
		assert(nblocks < MAX_BLOCKS);
		char *s = NULL;
		size_t sz = 0, cap = 0;
		assert(jstr_io_readstdin(&s, &sz, &cap) == JSTR_RET_ERR);
		assert(s == NULL);
		assert(setrlimit(RLIMIT_AS, &old) == 0);
		for (size_t i = 0; i < nblocks; ++i)
			free(blocks[i]);
		free(blocks);
	}

	/* Growth reserve failure: the first 1 MiB fits in the caller's buffer,
	 * the doubling to 2 MiB does not fit under the limit. */
	{
		struct rlimit old, lim;
		FILE *statm = fopen("/proc/self/statm", "r");
		unsigned long pages = 0, res = 0;
		assert(statm);
		assert(fscanf(statm, "%lu %lu", &pages, &res) == 2);
		fclose(statm);

		char *fill = malloc(1u << 20);
		assert(fill);
		memset(fill, 'x', 1u << 20);
		assert(write(fd, fill, 1u << 20) == (ssize_t)(1u << 20));
		assert(write(fd, fill, 1u << 20) == (ssize_t)(1u << 20));
		free(fill);
		assert(lseek(fd, 0, SEEK_SET) == 0);
		assert(dup2(fd, STDIN_FILENO) == STDIN_FILENO);

		char *s = malloc(1u << 20);
		assert(s);
		size_t sz = 0, cap = 1u << 20;
		assert(getrlimit(RLIMIT_AS, &old) == 0);
		lim = old;
		lim.rlim_cur = pages * (unsigned long)sysconf(_SC_PAGESIZE) + (1u << 19);
		if (old.rlim_cur == RLIM_INFINITY || lim.rlim_cur < old.rlim_cur)
			assert(setrlimit(RLIMIT_AS, &lim) == 0);
		assert(jstr_io_readstdin(&s, &sz, &cap) == JSTR_RET_ERR);
		assert(setrlimit(RLIMIT_AS, &old) == 0);
		free(s);
		assert(lseek(fd, 0, SEEK_SET) == 0);
	}
#endif

	/* EINTR retry: the reader is blocked on a pipe while an interval timer
	 * without SA_RESTART keeps interrupting it; the child then writes. */
	{
		int p[2];
		assert(pipe(p) == 0);
		const pid_t pid = fork();
		assert(pid >= 0);
		if (pid == 0) {
			struct timespec ts = { 0, 300000000 };
			close(p[0]);
			nanosleep(&ts, NULL);
			(void)!write(p[1], "hello", 5);
			close(p[1]);
			_exit(0);
		}
		close(p[1]);
		assert(dup2(p[0], STDIN_FILENO) == STDIN_FILENO);
		close(p[0]);

		struct sigaction sa, oldsa;
		memset(&sa, 0, sizeof sa);
		sa.sa_handler = on_alarm;
		assert(sigaction(SIGALRM, &sa, &oldsa) == 0);
		struct itimerval it, oldit;
		memset(&it, 0, sizeof it);
		it.it_interval.tv_usec = 10000;
		it.it_value.tv_usec = 10000;
		assert(setitimer(ITIMER_REAL, &it, &oldit) == 0);
		alarm_count = 0;

		char *s = NULL;
		size_t sz = 0, cap = 0;
		const int r = jstr_io_readstdin(&s, &sz, &cap);

		memset(&it, 0, sizeof it);
		assert(setitimer(ITIMER_REAL, &it, NULL) == 0);
		assert(sigaction(SIGALRM, &oldsa, NULL) == 0);
		assert(r == JSTR_RET_SUCC);
		assert(sz == 5);
		assert(memcmp(s, "hello", 5) == 0);
		free(s);
		int status;
		assert(waitpid(pid, &status, 0) == pid);
		assert(WIFEXITED(status) && WEXITSTATUS(status) == 0);
	}

	assert(dup2(saved_in, STDIN_FILENO) == STDIN_FILENO);
	close(saved_in);
	close(fd);
	return EXIT_SUCCESS;
}
