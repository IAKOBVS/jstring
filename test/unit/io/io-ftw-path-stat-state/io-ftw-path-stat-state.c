/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* FTW entry state: every callback must see the entry's own full path and its
 * own stat result. Covers the non-*at fallback (path filled even when a
 * func_match without MATCHPATH accepted the entry) and a non-fatal stat
 * failure (dangling symlink) that must not leak the previous entry's st. */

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

struct seen {
	const char *file;
	size_t file_len;
	const char *dangling;
	size_t dangling_len;
	int file_hits;
	int dangling_hits;
};

static int
cb_record(const struct JSTR_IO_FTW *ftw, const void *args)
{
	struct seen *const s = (struct seen *)args;
	if (ftw->ep == NULL)
		return 0;
	if ((size_t)ftw->dirpath_len == s->file_len && memcmp(ftw->dirpath, s->file, s->file_len) == 0) {
		++s->file_hits;
		assert(S_ISREG(ftw->st->st_mode));
	} else if ((size_t)ftw->dirpath_len == s->dangling_len && memcmp(ftw->dirpath, s->dangling, s->dangling_len) == 0) {
		++s->dangling_hits;
		assert(!S_ISDIR(ftw->st->st_mode));
		assert(!S_ISREG(ftw->st->st_mode));
	}
	return 0;
}

static int
match_all(const char *fname, jstr_io_path_size_ty fname_len, const void *args)
{
	(void)fname;
	(void)fname_len;
	(void)args;
	return 0;
}

int
main(void)
{
	char tpl[] = "/tmp/jstr_ftw_state_XXXXXX";
	char file[256];
	char dangling[256];
	char rm[512];
	assert(mkdtemp(tpl) != NULL);
	assert(snprintf(file, sizeof file, "%s/file", tpl) > 0);
	assert(snprintf(dangling, sizeof dangling, "%s/dangling", tpl) > 0);
	FILE *fp = fopen(file, "w");
	assert(fp != NULL);
	fclose(fp);
	assert(symlink("no-such-target", dangling) == 0);

	struct seen s;
	memset(&s, 0, sizeof s);
	s.file = file;
	s.file_len = strlen(file);
	s.dangling = dangling;
	s.dangling_len = strlen(dangling);

	int ret = jstr_io_ftw_len(tpl, (jstr_io_path_size_ty)strlen(tpl), cb_record, &s, 0, match_all, NULL);
	assert(ret == JSTR_RET_SUCC);
	assert(s.file_hits == 1);
	assert(s.dangling_hits == 1);

	assert(snprintf(rm, sizeof rm, "rm -rf %s", tpl) > 0);
	assert(system(rm) == 0);
	return 0;
}
