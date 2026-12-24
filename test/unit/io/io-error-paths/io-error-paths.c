/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Error paths in io.h that need unusual file descriptors, allocation
 * failures, or a full pipe: reserve failures, read/write failures on
 * directories and device files, popen/pclose failures, partial writev, and
 * the REG-only ftw shortcut. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "jstr.h"
#include "io.h"

/* Let the sanitizer allocator return NULL for deliberately impossible
 * allocations so the library error paths are observed instead of an abort. */
const char *
__asan_default_options(void)
{
	return "allocator_may_return_null=1";
}

const char *
__tsan_default_options(void)
{
	return "allocator_may_return_null=1";
}

static volatile sig_atomic_t alarm_count;

static void
on_alarm(int sig)
{
	(void)sig;
	++alarm_count;
}

static int
cb(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)ftw;
	(void)args;
	return JSTR_IO_FTW_RET_CONTINUE;
}

/* Fill a non-blocking pipe completely, then leave `keep_free` bytes room.
 * The read end must stay open so writes fail with EAGAIN, not SIGPIPE. */
static void
fill_pipe(int wfd, int rfd, size_t keep_free)
{
	const int flags = fcntl(wfd, F_GETFL);
	assert(flags >= 0);
	assert(fcntl(wfd, F_SETFL, flags | O_NONBLOCK) == 0);
	char b[4096];
	memset(b, 'x', sizeof b);
	while (write(wfd, b, sizeof b) > 0) {}
	if (keep_free) {
		char t[4096];
		assert(read(rfd, t, keep_free) == (ssize_t)keep_free);
	}
}

#if !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
static unsigned long
vm_size(void)
{
	FILE *f = fopen("/proc/self/statm", "r");
	unsigned long pages = 0, res = 0;
	assert(f);
	assert(fscanf(f, "%lu %lu", &pages, &res) == 2);
	fclose(f);
	return pages * (unsigned long)sysconf(_SC_PAGESIZE);
}
#endif

int
main(void)
{
	char tmpdir[] = "/tmp/jstr_io_err_XXXXXX";
	assert(mkdtemp(tmpdir));

	char *s = NULL;
	size_t sz = 0, cap = 0;
	struct stat st;

	/* ELF signature short-circuits the NUL scan. */
	assert(jstr_io_isbinary_atleast("\x7f" "ELF", 4, 0) == 1);

	int fd = open("/dev/null", O_RDONLY);
	assert(fd >= 0);
	/* readfilefd_len: reserve failure. */
	assert(jstr_io_readfilefd_len(&s, &sz, &cap, fd, SIZE_MAX / 2) == JSTR_RET_ERR);
	close(fd);
	/* readfilefd_len: read error (directory). */
	fd = open(tmpdir, O_RDONLY);
	assert(fd >= 0);
	assert(jstr_io_readfilefd_len(&s, &sz, &cap, fd, 1) == JSTR_RET_ERR);
	close(fd);
	free(s);
	s = NULL;
	sz = 0;
	cap = 0;

	/* freadfilefp_len: reserve failure. */
	FILE *fp = fopen("/dev/null", "r");
	assert(fp);
	assert(jstr_io_freadfilefp_len(&s, &sz, &cap, fp, SIZE_MAX / 2) == JSTR_RET_ERR);
	fclose(fp);

	/* freadfilefp: fileno() < 0 for a memory stream. */
	{
		char mb[16];
		fp = fmemopen(mb, sizeof mb, "r");
		assert(fp);
		assert(jstr_io_freadfilefp(&s, &sz, &cap, "x", fp, &st) == JSTR_RET_ERR);
		fclose(fp);
	}

	/* freadfile_len: helper failure. */
	assert(jstr_io_freadfile_len(&s, &sz, &cap, "/dev/null", "r", SIZE_MAX / 2) == JSTR_RET_ERR);
	/* freadfile: read failure on a directory. */
	assert(jstr_io_freadfile(&s, &sz, &cap, tmpdir, "r", &st) == JSTR_RET_ERR);
	/* readfile_len: helper failure on a directory. */
	assert(jstr_io_readfile_len(&s, &sz, &cap, tmpdir, O_RDONLY, 1) == JSTR_RET_ERR);
	/* readfile: lseek failure on a directory. */
	assert(jstr_io_readfile(&s, &sz, &cap, tmpdir, O_RDONLY) == JSTR_RET_ERR);

	/* readfile: reserve failure on a huge sparse file. */
	{
		char sparse[256];
		snprintf(sparse, sizeof sparse, "%s/sparse", tmpdir);
		int sfd = open(sparse, O_RDWR | O_CREAT | O_TRUNC, 0600);
		assert(sfd >= 0);
		assert(ftruncate(sfd, (off_t)1 << 62) == 0);
		close(sfd);
		assert(jstr_io_readfile(&s, &sz, &cap, sparse, O_RDONLY) == JSTR_RET_ERR);
		unlink(sparse);
	}

	/* readfile: pread hits EOF because sysfs reports a larger size. */
	assert(jstr_io_readfile(&s, &sz, &cap, "/sys/devices/system/cpu/online", O_RDONLY) == JSTR_RET_ERR);
	free(s);
	s = NULL;
	sz = 0;
	cap = 0;

	/* expandtildefirst: reserve failure. */
	s = malloc(8);
	assert(s);
	strcpy(s, "~");
	sz = SIZE_MAX / 2;
	cap = 0;
	assert(jstr_io_expandtildefirst(&s, &sz, &cap) == JSTR_RET_ERR);
	free(s);
	s = NULL;
	sz = 0;
	cap = 0;

	/* appendpath_len: reserve failure. */
	assert(jstr_io_appendpath_len(&s, &sz, &cap, "x", SIZE_MAX / 2) == JSTR_RET_ERR);

	/* ftw: REG flag on a non-regular root returns success early. */
	const size_t plen = strlen("/dev/null");
	assert(jstr_io_ftw_len("/dev/null", plen, cb, NULL, JSTR_IO_FTW_REG, NULL, NULL) == JSTR_RET_SUCC);

	/* fwritefilefp_len: fwrite failure (full pipe, unbuffered). */
	{
		int p[2];
		assert(pipe(p) == 0);
		fill_pipe(p[1], p[0], 0);
		fp = fdopen(p[1], "w");
		assert(fp);
		assert(setvbuf(fp, NULL, _IONBF, 0) == 0);
		assert(jstr_io_fwritefilefp_len("abc", 3, fp) == JSTR_RET_ERR);
		fclose(fp);
		close(p[0]);
	}

	/* fwritefilefp_len: putc failure after a successful fwrite. */
	{
		int p[2];
		char *big = malloc(4096);
		assert(big);
		memset(big, 'a', 4096);
		assert(pipe(p) == 0);
		fill_pipe(p[1], p[0], 4096);
		fp = fdopen(p[1], "w");
		assert(fp);
		assert(setvbuf(fp, NULL, _IONBF, 0) == 0);
		assert(jstr_io_fwritefilefp_len(big, 4096, fp) == JSTR_RET_ERR);
		fclose(fp);
		close(p[0]);
		free(big);
	}

	/* writefile_len: open failure. */
	assert(jstr_io_writefile_len("abc", 3, "/nonexistent-jstr-dir/f", O_WRONLY | O_CREAT, 0644) == JSTR_RET_ERR);
	/* writefile_len: write failure on /dev/full. */
	assert(jstr_io_writefile_len("abc", 3, "/dev/full", O_WRONLY, 0644) == JSTR_RET_ERR);

	/* fwritefile_len: helper failure (unbuffered write to /dev/full). */
	{
		char *big = malloc(1u << 16);
		assert(big);
		memset(big, 'a', 1u << 16);
		assert(jstr_io_fwritefile_len(big, 1u << 16, "/dev/full", "w") == JSTR_RET_ERR);
		free(big);
	}
	/* fwritefile_len: fclose failure after a buffered write to /dev/full. */
	assert(jstr_io_fwritefile_len("abc", 3, "/dev/full", "w") == JSTR_RET_ERR);

	/* freadfile_len: open failure. */
	assert(jstr_io_freadfile_len(&s, &sz, &cap, "/nonexistent-jstr-dir/f", "r", 0) == JSTR_RET_ERR);
	/* readfile_len: open failure. */
	assert(jstr_io_readfile_len(&s, &sz, &cap, "/nonexistent-jstr-dir/f", O_RDONLY, 0) == JSTR_RET_ERR);

	/* writefilefd_len: partial writev with more than one byte left. */
	{
		int p[2];
		char *big = malloc(5000);
		assert(big);
		memset(big, 'a', 5000);
		assert(pipe(p) == 0);
		fill_pipe(p[1], p[0], 4096);
		assert(jstr_io_writefilefd_len(big, 5000, p[1]) == JSTR_RET_ERR);
		close(p[0]);
		close(p[1]);
		free(big);
	}

	/* writefilefd_len: partial writev with exactly one byte left. */
	{
		int p[2];
		char *big = malloc(4096);
		assert(big);
		memset(big, 'a', 4096);
		assert(pipe(p) == 0);
		fill_pipe(p[1], p[0], 4096);
		assert(jstr_io_writefilefd_len(big, 4096, p[1]) == JSTR_RET_ERR);
		close(p[0]);
		close(p[1]);
		free(big);
	}

	/* writefilefd_len: writev interrupted by a signal (EINTR) is retried.
	 * A child drains the full pipe after the alarm so the retry succeeds. */
	{
		int p[2];
		assert(pipe(p) == 0);
		fill_pipe(p[1], p[0], 0);
		/* fill_pipe left the write end non-blocking; writev must block. */
		const int pflags = fcntl(p[1], F_GETFL);
		assert(pflags >= 0);
		assert(fcntl(p[1], F_SETFL, pflags & ~O_NONBLOCK) == 0);
		const pid_t drainer = fork();
		assert(drainer >= 0);
		if (drainer == 0) {
			char t[4096];
			sleep(2);
			/* A whole page must be freed: space read from the head of
			 * a full pipe is not writable at the tail. */
			(void)read(p[0], t, sizeof t);
			_exit(0);
		}
		struct sigaction sa, oldsa;
		memset(&sa, 0, sizeof sa);
		sa.sa_handler = on_alarm;
		sa.sa_flags = 0; /* no SA_RESTART: writev must return EINTR */
		assert(sigaction(SIGALRM, &sa, &oldsa) == 0);
		alarm_count = 0;
		alarm(1);
		assert(jstr_io_writefilefd_len("x\n", 2, p[1]) == JSTR_RET_SUCC);
		alarm(0);
		assert(sigaction(SIGALRM, &oldsa, NULL) == 0);
		assert(alarm_count > 0);
		int wstatus;
		assert(waitpid(drainer, &wstatus, 0) == drainer);
		assert(WIFEXITED(wstatus) && WEXITSTATUS(wstatus) == 0);
		close(p[0]);
		close(p[1]);
	}

	/* readsystem: popen failure under an fd limit. */
	{
		struct rlimit old, lim;
		assert(getrlimit(RLIMIT_NOFILE, &old) == 0);
		lim = old;
		lim.rlim_cur = 3;
		assert(setrlimit(RLIMIT_NOFILE, &lim) == 0);
		assert(jstr_io_readsystem(&s, &sz, &cap, "echo hi") == JSTR_RET_ERR);
		assert(setrlimit(RLIMIT_NOFILE, &old) == 0);
	}

	/* readsystem: pclose reports failure when SIGCHLD is ignored. */
	{
		struct sigaction ign, oldsa;
		memset(&ign, 0, sizeof ign);
		ign.sa_handler = SIG_IGN;
		assert(sigaction(SIGCHLD, &ign, &oldsa) == 0);
		assert(jstr_io_readsystem(&s, &sz, &cap, "echo hi") == JSTR_RET_ERR);
		assert(sigaction(SIGCHLD, &oldsa, NULL) == 0);
	}

	/* readsystem: ferror while draining, when the child stalls after the
	 * first page and a signal interrupts the blocking fread. */
	{
		struct sigaction sa, oldsa;
		struct itimerval it, oldit;
		memset(&sa, 0, sizeof sa);
		sa.sa_handler = on_alarm;
		assert(sigaction(SIGALRM, &sa, &oldsa) == 0);
		memset(&it, 0, sizeof it);
		it.it_interval.tv_usec = 20000;
		it.it_value.tv_usec = 20000;
		assert(setitimer(ITIMER_REAL, &it, &oldit) == 0);
		alarm_count = 0;
		assert(jstr_io_readsystem(&s, &sz, &cap, "head -c 8192 /dev/zero; sleep 1") == JSTR_RET_ERR);
		memset(&it, 0, sizeof it);
		assert(setitimer(ITIMER_REAL, &it, NULL) == 0);
		assert(sigaction(SIGALRM, &oldsa, NULL) == 0);
		assert(alarm_count > 0);
	}

#if !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
	/* readsystem: reserveexactalways failure while draining output. */
	{
		struct rlimit old, lim;
		assert(getrlimit(RLIMIT_AS, &old) == 0);
		lim = old;
		lim.rlim_cur = vm_size() + 32u * 1024u * 1024u;
		if (old.rlim_cur == RLIM_INFINITY || lim.rlim_cur < old.rlim_cur)
			assert(setrlimit(RLIMIT_AS, &lim) == 0);
		assert(jstr_io_readsystem(&s, &sz, &cap, "yes") == JSTR_RET_ERR);
		assert(setrlimit(RLIMIT_AS, &old) == 0);
	}
#endif

	free(s);
	char cmd[300];
	snprintf(cmd, sizeof cmd, "rm -rf %s", tmpdir);
	assert(system(cmd) == 0);
	return EXIT_SUCCESS;
}
