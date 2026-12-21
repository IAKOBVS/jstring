/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* jstr_io_ftw_len() stat-failure and root-error paths:
 *  - a dangling symlink makes stat() fail with ENOENT (non-fatal): the callback
 *    still runs for it without REG|DIR, and it is skipped with REG|DIR,
 *  - a symlink loop makes stat() fail with ELOOP (fatal): the walk errors,
 *  - a dangling symlink as the root path makes open() fail,
 *  - an unreadable regular file as the root path makes open() fail (non-root),
 *  - callback return mapping at the root (SKIP_SUBTREE/SKIP_SIBLINGS/STOP and
 *    an invalid value) and an invalid nested value. */

#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "jstr.h"
#include "io.h"

/* io.h only opens the root path when fdopendir/openat are available. */
#if defined(JSTR_HAVE_FDOPENDIR) && defined(JSTR_HAVE_ATFILE) && JSTR_HAVE_FDOPENDIR && JSTR_HAVE_ATFILE
#	define TEST_USE_ATFILE 1
#else
#	define TEST_USE_ATFILE 0
#endif

static int n_visits;

static int
cb_count(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)ftw;
	(void)args;
	++n_visits;
	return 0;
}

static int
cb_root_skip_subtree(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)args;
	++n_visits;
	if (ftw->ep == NULL)
		return JSTR_IO_FTW_RET_SKIP_SUBTREE;
	return JSTR_IO_FTW_RET_CONTINUE;
}

static int
cb_root_skip_siblings(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)args;
	++n_visits;
	if (ftw->ep == NULL)
		return JSTR_IO_FTW_RET_SKIP_SIBLINGS;
	return JSTR_IO_FTW_RET_CONTINUE;
}

static int
cb_root_stop(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)args;
	++n_visits;
	return ftw->ep == NULL ? JSTR_IO_FTW_RET_STOP : JSTR_IO_FTW_RET_CONTINUE;
}

static int
cb_invalid_root(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)ftw;
	(void)args;
	++n_visits;
	return -1;
}

static int
cb_invalid_nested(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)args;
	++n_visits;
	return ftw->ep == NULL ? JSTR_IO_FTW_RET_CONTINUE : -1;
}

static void
create_file(const char *path)
{
	FILE *f = fopen(path, "w");
	assert(f != NULL);
	fputc('x', f);
	fclose(f);
}

int
main(void)
{
	char tmpdir[256];
	char p[512];
	jstr_io_path_size_ty dlen;
	int ret;

	snprintf(tmpdir, sizeof tmpdir, "/tmp/jstr_ftw_err_XXXXXX");
	assert(mkdtemp(tmpdir));
	dlen = (jstr_io_path_size_ty)strlen(tmpdir);

	snprintf(p, sizeof p, "%s/file", tmpdir);
	create_file(p);
	snprintf(p, sizeof p, "%s/sub", tmpdir);
	assert(mkdir(p, 0755) == 0);
	snprintf(p, sizeof p, "%s/dangling", tmpdir);
	assert(symlink("no-such-target", p) == 0);

	/* Non-fatal ENOENT from stat(): with no flags the entry still reaches
	 * the callback. */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL, 0, NULL, NULL);
	assert(ret == JSTR_RET_SUCC);
	assert(n_visits == 4); /* root + file + sub + dangling */

	/* With REG|DIR the unstat-able entry is skipped. */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL, JSTR_IO_FTW_REG | JSTR_IO_FTW_DIR, NULL, NULL);
	assert(ret == JSTR_RET_SUCC);
	assert(n_visits == 3); /* root + file + sub */

	/* NOSUBDIR together with REG: directories are not recursed into. */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL, JSTR_IO_FTW_REG | JSTR_IO_FTW_NOSUBDIR, NULL, NULL);
	assert(ret == JSTR_RET_SUCC);
	assert(n_visits == 1); /* file only */

	/* NOSUBDIR combined with DIR: the flag combination still terminates. */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL,
	    JSTR_IO_FTW_REG | JSTR_IO_FTW_DIR | JSTR_IO_FTW_NOSUBDIR, NULL, NULL);
	assert(ret == JSTR_RET_SUCC);
	assert(n_visits == 3); /* root + file + sub, no recursion */

	/* NOSTAT with DIR: no stat is performed; the walk still terminates.
	 * Entry classification is only meaningful when the platform exposes
	 * d_type, so no visit count is asserted here. */
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL,
	    JSTR_IO_FTW_REG | JSTR_IO_FTW_DIR | JSTR_IO_FTW_NOSTAT, NULL, NULL);
	assert(ret == JSTR_RET_SUCC);

	/* Root callback SKIP_SUBTREE / SKIP_SIBLINGS degrade to RECURSE. */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_root_skip_subtree, NULL,
	    JSTR_IO_FTW_REG | JSTR_IO_FTW_DIR | JSTR_IO_FTW_ACTIONRETVAL, NULL, NULL);
	assert(ret == JSTR_RET_SUCC);
	assert(n_visits == 3);

	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_root_skip_siblings, NULL,
	    JSTR_IO_FTW_REG | JSTR_IO_FTW_DIR | JSTR_IO_FTW_ACTIONRETVAL, NULL, NULL);
	assert(ret == JSTR_RET_SUCC);
	assert(n_visits == 3);

	/* Root callback STOP ends the walk (RET_STOP == JSTR_RET_SUCC). */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_root_stop, NULL,
	    JSTR_IO_FTW_REG | JSTR_IO_FTW_DIR | JSTR_IO_FTW_ACTIONRETVAL, NULL, NULL);
	assert(ret == JSTR_IO_FTW_RET_STOP);
	assert(n_visits == 1);

	/* Invalid root value with ACTIONRETVAL is an error. */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_invalid_root, NULL, JSTR_IO_FTW_ACTIONRETVAL, NULL, NULL);
	assert(ret == JSTR_RET_ERR);

	/* Invalid nested value with ACTIONRETVAL stops the walk. */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_invalid_nested, NULL, JSTR_IO_FTW_ACTIONRETVAL, NULL, NULL);
	assert(ret == JSTR_IO_FTW_RET_STOP);

	/* Invalid root value without ACTIONRETVAL is also an error. */
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_invalid_root, NULL, 0, NULL, NULL);
	assert(ret == JSTR_RET_ERR);

	/* A dangling symlink as the root path: open() fails with ENOENT. */
	snprintf(p, sizeof p, "%s/dangling", tmpdir);
	ret = jstr_io_ftw_len(p, (jstr_io_path_size_ty)strlen(p), cb_count, NULL, 0, NULL, NULL);
	assert(ret == JSTR_RET_ERR);

	if (geteuid() != 0) {
		/* An unreadable regular file as the root path: open() fails when
		 * the root is opened; the fallback only stat()s it. */
		snprintf(p, sizeof p, "%s/noread", tmpdir);
		create_file(p);
		assert(chmod(p, 0000) == 0);
		ret = jstr_io_ftw_len(p, (jstr_io_path_size_ty)strlen(p), cb_count, NULL, 0, NULL, NULL);
		if (TEST_USE_ATFILE)
			assert(ret == JSTR_RET_ERR);
		else
			assert(ret == JSTR_RET_SUCC);
		assert(chmod(p, 0600) == 0);
	}

	/* A symlink loop makes stat() fail with ELOOP (fatal). */
	snprintf(p, sizeof p, "%s/loop", tmpdir);
	assert(symlink("loop", p) == 0);
	n_visits = 0;
	ret = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL, 0, NULL, NULL);
	assert(ret == JSTR_RET_ERR);

	snprintf(p, sizeof p, "rm -rf %s", tmpdir);
	assert(system(p) == 0);
	return EXIT_SUCCESS;
}
