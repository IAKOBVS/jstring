/* SPDX-License-Identifier: MIT */
/* STATE_MACHINES.md: IO-2 (root "/" skips stat, callback reads uninitialized st)
 *
 * jstr_io_ftw_len("/", 1, ...) short-circuits with `goto ftw` before the
 * fstat()/stat() block, so the callback for the root receives a struct stat
 * that was never initialized. The stack slot is primed here by walking a
 * regular file first with the same call shape, so the stale value is a
 * regular-file mode instead of S_IFDIR.
 *
 * Regression test: the root callback must receive a stat of "/" itself.
 */

#ifndef _POSIX_C_SOURCE
#	define _POSIX_C_SOURCE 200809L
#endif

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "jstr.h"
#include "io.h"

static int root_seen;
static mode_t primed_mode;

static int
cb_prime(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)args;
	primed_mode = ftw->st->st_mode;
	return 0;
}

static int
cb_root(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)args;
	if (ftw->ep == NULL) {
		root_seen = 1;
		assert(strcmp(ftw->dirpath, "/") == 0);
		assert(ftw->dirpath_len == 0);
		assert(S_ISDIR(ftw->st->st_mode));
	}
	return JSTR_IO_FTW_RET_STOP;
}

int
main(void)
{
	char tmpdir[] = "/tmp/jstr_contradiction_root_stat_XXXXXX";
	assert(mkdtemp(tmpdir) != NULL);
	char path[256];
	assert(snprintf(path, sizeof(path), "%s/f", tmpdir) > 0);
	FILE *fp = fopen(path, "w");
	assert(fp != NULL);
	fputc('x', fp);
	fclose(fp);

	/* Prime the stack slot jstr_io_ftw_len() will reuse for its stat. */
	assert(jstr_io_ftw_len(path, (jstr_io_path_size_ty)strlen(path), cb_prime, NULL, 0, NULL, NULL) == JSTR_RET_SUCC);
	assert(S_ISREG(primed_mode));

	assert(jstr_io_ftw_len("/", 1, cb_root, NULL, JSTR_IO_FTW_DIR | JSTR_IO_FTW_ACTIONRETVAL, NULL, NULL) == JSTR_IO_FTW_RET_STOP);
	assert(root_seen);

	assert(unlink(path) == 0);
	assert(rmdir(tmpdir) == 0);
	return EXIT_SUCCESS;
}
