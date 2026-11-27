#define _POSIX_C_SOURCE 200809L
#include "../../tests/test.h"
#include "io.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int gcount;
static int grecursion;
static int
cb_count(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)ftw;
	if (args)
		++*(int *)args;
	++gcount;
	return grecursion;
}

int
main(void)
{
	(void)jstr_internal_io_ftw_len;
	char tmpdir[] = "/tmp/jstr_iftwl_XXXXXX";
	assert(mkdtemp(tmpdir));
	char p[256];
	snprintf(p, sizeof p, "%s/a.txt", tmpdir);
	FILE *f = fopen(p, "w");
	assert(f);
	fputc('x', f);
	fclose(f);
	snprintf(p, sizeof p, "%s/sub", tmpdir);
	assert(!mkdir(p, 0700));
	snprintf(p, sizeof p, "%s/sub/b.txt", tmpdir);
	f = fopen(p, "w");
	assert(f);
	fclose(f);

	gcount = 0;
	grecursion = JSTR_IO_FTW_RET_CONTINUE;
	jstr_io_path_size_ty dlen = (jstr_io_path_size_ty)strlen(tmpdir);
	int r = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL, JSTR_IO_FTW_REG | JSTR_IO_FTW_NOHIDDEN, NULL, NULL);
	assert(r == 0);
	assert(gcount >= 2);

	gcount = 0;
	grecursion = JSTR_IO_FTW_RET_CONTINUE;
	r = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL, JSTR_IO_FTW_REG | JSTR_IO_FTW_DIR | JSTR_IO_FTW_NOHIDDEN, NULL, NULL);
	assert(r == 0);
	assert(gcount >= 3);

	gcount = 0;
	grecursion = JSTR_IO_FTW_RET_CONTINUE;
	r = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL, JSTR_IO_FTW_ACTIONRETVAL | JSTR_IO_FTW_REG | JSTR_IO_FTW_NOHIDDEN, NULL, NULL);
	assert(r == 0);
	assert(gcount >= 2);

	gcount = 0;
	grecursion = JSTR_IO_FTW_RET_STOP;
	r = jstr_io_ftw_len(tmpdir, dlen, cb_count, NULL, JSTR_IO_FTW_ACTIONRETVAL | JSTR_IO_FTW_REG | JSTR_IO_FTW_NOHIDDEN, NULL, NULL);
	assert(r == JSTR_IO_FTW_RET_STOP);
	assert(gcount == 1);

	snprintf(p, sizeof p, "%s/a.txt", tmpdir);
	dlen = (jstr_io_path_size_ty)strlen(p);
	gcount = 0;
	grecursion = 0;
	r = jstr_io_ftw_len(p, dlen, cb_count, NULL, 0, NULL, NULL);
	assert(r == 0);
	assert(gcount == 1);

	errno = 0;
	gcount = 0;
	r = jstr_io_ftw_len(tmpdir, 0, cb_count, NULL, 0, NULL, NULL);
	assert(r != 0);
	assert(errno == ENOENT);
	assert(gcount == 0);

	errno = 0;
	gcount = 0;
	r = jstr_io_ftw_len(tmpdir, (jstr_io_path_size_ty)JSTR_IO_PATH_MAX, cb_count, NULL, 0, NULL, NULL);
	assert(r != 0);
	assert(errno == ENAMETOOLONG);
	assert(gcount == 0);

	char cmd[256];
	snprintf(cmd, sizeof cmd, "rm -rf %s", tmpdir);
	assert(!system(cmd));
	return 0;
}
