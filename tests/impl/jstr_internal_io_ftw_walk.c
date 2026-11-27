/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#define _POSIX_C_SOURCE 200809L

#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "jstr.h"
#include "io.h"

#define WALK_MAX_NAMES 32
#define WALK_NAME_SIZE 80

static int gcount;
static int g_ret = 0;
static char gnames[WALK_MAX_NAMES][WALK_NAME_SIZE];

static int
cb_record(const struct JSTR_IO_FTW *ftw, const void *args)
{
	(void)args;
	const char *const name = ftw->ep ? ftw->ep->d_name : ftw->dirpath;
	if (gcount < WALK_MAX_NAMES && name)
		snprintf(gnames[gcount], WALK_NAME_SIZE, "%.79s", name);
	++gcount;
	return g_ret;
}

static int
has_name(const char *name)
{
	for (int i = 0; i < gcount && i < WALK_MAX_NAMES; ++i)
		if (!strcmp(gnames[i], name))
			return 1;
	return 0;
}

static void
init_data(struct jstr_internal_io_ftw_data *a, char *path, struct stat *st, int flags, int ret)
{
	memset(a, 0, sizeof *a);
	memset(st, 0, sizeof *st);
	memset(gnames, 0, sizeof gnames);
	gcount = 0;
	g_ret = ret;
	a->func = cb_record;
	a->func_args = &g_ret;
	a->ftw.dirpath = path;
	a->ftw.dirpath_len = (jstr_io_path_size_ty)strlen(path);
	a->ftw.st = st;
	a->ftw_flags = flags;
}

int
main(void)
{
	char tmpdir[] = "/tmp/jstr_ftw_walk_XXXXXX";
	assert(mkdtemp(tmpdir));
	char path[512];
	char cmd[768];
	struct jstr_internal_io_ftw_data a;
	struct stat st;
	jstr_internal_io_ftw_state_ty state;
	int r, dirfd;

	snprintf(path, sizeof path, "%s/a.txt", tmpdir);
	FILE *f = fopen(path, "w");
	assert(f);
	fclose(f);
	snprintf(path, sizeof path, "%s/.hidden", tmpdir);
	f = fopen(path, "w");
	assert(f);
	fclose(f);
	snprintf(path, sizeof path, "%s/sub", tmpdir);
	assert(!mkdir(path, 0700));
	snprintf(path, sizeof path, "%s/sub/b.txt", tmpdir);
	f = fopen(path, "w");
	assert(f);
	fclose(f);
	snprintf(path, sizeof path, "%s/link", tmpdir);
	assert(!symlink("a.txt", path));

	snprintf(path, sizeof path, "%s", tmpdir);
	init_data(&a, path, &st, 0, 0);
	dirfd = open(path, O_RDONLY);
	assert(dirfd >= 0);
	state = JSTR_INTERNAL_IO_FTW_FINISH;
	r = jstr_internal_io_ftw_walk(&a, a.ftw.dirpath_len, dirfd, &state);
	assert(r == 0);
	assert(state == JSTR_INTERNAL_IO_FTW_FINISH);
	assert(gcount >= 4);
	assert(has_name("a.txt"));
	assert(has_name(".hidden"));
	assert(has_name("sub"));
	assert(has_name("b.txt"));

	snprintf(path, sizeof path, "%s", tmpdir);
	init_data(&a, path, &st, JSTR_IO_FTW_REG | JSTR_IO_FTW_DIR | JSTR_IO_FTW_NOHIDDEN, 0);
	dirfd = open(path, O_RDONLY);
	assert(dirfd >= 0);
	state = JSTR_INTERNAL_IO_FTW_FINISH;
	r = jstr_internal_io_ftw_walk(&a, a.ftw.dirpath_len, dirfd, &state);
	assert(r == 0);
	assert(state == JSTR_INTERNAL_IO_FTW_FINISH);
	assert(gcount >= 3);
	assert(has_name("a.txt"));
	assert(has_name("sub"));
	assert(has_name("b.txt"));
	assert(!has_name(".hidden"));

	snprintf(path, sizeof path, "%s", tmpdir);
	init_data(&a, path, &st, JSTR_IO_FTW_REG | JSTR_IO_FTW_NOHIDDEN, 0);
	dirfd = open(path, O_RDONLY);
	assert(dirfd >= 0);
	state = JSTR_INTERNAL_IO_FTW_FINISH;
	r = jstr_internal_io_ftw_walk(&a, a.ftw.dirpath_len, dirfd, &state);
	assert(r == 0);
	assert(state == JSTR_INTERNAL_IO_FTW_FINISH);
	assert(gcount >= 2);
	assert(has_name("a.txt"));
	assert(has_name("b.txt"));
	assert(!has_name("sub"));
	assert(!has_name(".hidden"));

	snprintf(path, sizeof path, "%s", tmpdir);
	init_data(&a, path, &st, JSTR_IO_FTW_ACTIONRETVAL | JSTR_IO_FTW_REG | JSTR_IO_FTW_NOHIDDEN, JSTR_IO_FTW_RET_STOP);
	dirfd = open(path, O_RDONLY);
	assert(dirfd >= 0);
	state = JSTR_INTERNAL_IO_FTW_FINISH;
	r = jstr_internal_io_ftw_walk(&a, a.ftw.dirpath_len, dirfd, &state);
	assert(r == 0);
	assert(state == JSTR_INTERNAL_IO_FTW_STOP);
	assert(gcount >= 1);

	snprintf(path, sizeof path, "%s/a.txt", tmpdir);
	init_data(&a, path, &st, 0, 0);
	dirfd = open(path, O_RDONLY);
	assert(dirfd >= 0);
	errno = 0;
	state = JSTR_INTERNAL_IO_FTW_FINISH;
	r = jstr_internal_io_ftw_walk(&a, a.ftw.dirpath_len, dirfd, &state);
	assert(r != 0);
	assert(state == JSTR_INTERNAL_IO_FTW_ERROR);
	assert(errno == ENOTDIR);

	snprintf(path, sizeof path, "%s", tmpdir);
	init_data(&a, path, &st, JSTR_IO_FTW_NOHIDDEN, 0);
	a.ftw.dirpath_len = (jstr_io_path_size_ty)(JSTR_IO_PATH_MAX - 1);
	dirfd = open(path, O_RDONLY);
	assert(dirfd >= 0);
	errno = 0;
	state = JSTR_INTERNAL_IO_FTW_FINISH;
	r = jstr_internal_io_ftw_walk(&a, a.ftw.dirpath_len, dirfd, &state);
	assert(r != 0);
	assert(state == JSTR_INTERNAL_IO_FTW_ERROR);
	assert(errno == ENAMETOOLONG);

	snprintf(cmd, sizeof cmd, "rm -rf %s", tmpdir);
	assert(!system(cmd));
	return EXIT_SUCCESS;
}
