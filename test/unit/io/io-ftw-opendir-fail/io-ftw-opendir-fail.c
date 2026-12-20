/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* jstr_io_ftw_len() when opendir() fails inside the walk: the non-fatal
 * EACCES branches (plain callback, REG-only shortcut, func_match) and the
 * fatal errno branch (EMFILE under an fd limit). */

#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700

#include <assert.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <unistd.h>

#include "jstr.h"
#include "io.h"

static size_t cb_count;
static int cb_saw_locked;

static int
cb(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)args;
	++cb_count;
	if (ftw->dirpath_len >= 6 && strcmp(ftw->dirpath + ftw->dirpath_len - 6, "locked") == 0)
		cb_saw_locked = 1;
	return JSTR_IO_FTW_RET_CONTINUE;
}

static int
match_always(const char *fname, jstr_io_path_size_ty fname_len, const void *args)
{
	(void)fname;
	(void)fname_len;
	(void)args;
	return 1;
}

int
main(void)
{
	char tmpdir[64];
	snprintf(tmpdir, sizeof tmpdir, "/tmp/jstr_ftw_fail_%ld", (long)getpid());
	assert(mkdir(tmpdir, 0700) == 0);
	char locked[1024];
	char inner[2048];
	snprintf(locked, sizeof locked, "%s/locked", tmpdir);
	assert(mkdir(locked, 0700) == 0);
	snprintf(inner, sizeof inner, "%s/sub1", locked);
	assert(mkdir(inner, 0700) == 0);
	snprintf(inner, sizeof inner, "%s/sub1/sub2", locked);
	assert(mkdir(inner, 0700) == 0);
	snprintf(inner, sizeof inner, "%s/sub1/sub2/sub3", locked);
	assert(mkdir(inner, 0700) == 0);
	snprintf(inner, sizeof inner, "%s/sub1/sub2/sub3/file", locked);
	int fd = open(inner, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	assert(fd >= 0);
	assert(write(fd, "x", 1) == 1);
	close(fd);

	/* Non-root only: root can read a 0000 directory. */
	if (geteuid() != 0) {
		assert(chmod(locked, 0000) == 0);

		/* Non-fatal EACCES: plain walk calls the callback on the dir. */
		cb_count = 0;
		cb_saw_locked = 0;
		assert(jstr_io_ftw_len(tmpdir, strlen(tmpdir), cb, NULL, 0, NULL, NULL) == JSTR_RET_SUCC);
		assert(cb_saw_locked);

		/* Non-fatal EACCES with REG only: finish without a callback. */
		cb_count = 0;
		assert(jstr_io_ftw_len(tmpdir, strlen(tmpdir), cb, NULL, JSTR_IO_FTW_REG, NULL, NULL) == JSTR_RET_SUCC);

		/* Non-fatal EACCES with func_match accepting the path. */
		cb_count = 0;
		assert(jstr_io_ftw_len(tmpdir, strlen(tmpdir), cb, NULL, 0, match_always, NULL) == JSTR_RET_SUCC);

		assert(chmod(locked, 0700) == 0);
	}

#if !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
	/* Fatal errno: fdopendir() cannot allocate its DIR under a tight
	 * address-space limit, so the walk reports an error instead of
	 * treating it as a non-fatal open failure. */
	{
		struct rlimit old, lim;
		FILE *statm = fopen("/proc/self/statm", "r");
		unsigned long pages = 0, res = 0;
		assert(statm);
		assert(fscanf(statm, "%lu %lu", &pages, &res) == 2);
		fclose(statm);
		assert(getrlimit(RLIMIT_AS, &old) == 0);
		lim = old;
		lim.rlim_cur = pages * (unsigned long)sysconf(_SC_PAGESIZE) + 4096;
		if (old.rlim_cur == RLIM_INFINITY || lim.rlim_cur < old.rlim_cur)
			assert(setrlimit(RLIMIT_AS, &lim) == 0);
		const int r = jstr_io_ftw_len(tmpdir, strlen(tmpdir), cb, NULL, 0, NULL, NULL);
		assert(setrlimit(RLIMIT_AS, &old) == 0);
		assert(r == JSTR_RET_ERR);
	}
#endif

	unlink(inner);
	snprintf(inner, sizeof inner, "%s/sub1/sub2/sub3", locked);
	rmdir(inner);
	snprintf(inner, sizeof inner, "%s/sub1/sub2", locked);
	rmdir(inner);
	snprintf(inner, sizeof inner, "%s/sub1", locked);
	rmdir(inner);
	rmdir(locked);
	rmdir(tmpdir);
	return EXIT_SUCCESS;
}
