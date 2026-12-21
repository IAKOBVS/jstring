/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Zero-length regex matches on a non-empty subject exercise the in-place
 * iterator's zero-advance path: after an empty match the iterator copies
 * one byte forward so it cannot loop forever. Covers both the removal
 * (jstr_re_rmn_exec) and backreference-replacement
 * (jstr_re_rplcall_backref_len_exec) callers. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <regex.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"
#include "regex.h"

int
main(void)
{
	jstr_re_ty re = JSTR_INIT;
	char buf[16];
	char *s;
	size_t sz, cap;

	assert(jstr_re_comp(&re, "a*", 0) == JSTR_RE_RET_NOERROR);

	/* Two empty matches: each carries one byte forward, so the text is
	 * unchanged and both matches are counted. */
	strcpy(buf, "bbb");
	s = buf;
	sz = 3;
	cap = sizeof buf;
	assert(jstr_re_rmn_exec(&re, &s, &sz, &cap, 0, 2) == 2);
	assert(sz == 3);
	assert(memcmp(s, "bbb", 3) == 0);

	/* Exhausting every position yields one match per byte plus one at
	 * the end. */
	strcpy(buf, "bbb");
	s = buf;
	sz = 3;
	cap = sizeof buf;
	assert(jstr_re_rmn_exec(&re, &s, &sz, &cap, 0, 7) == 4);
	assert(sz == 3);
	assert(memcmp(s, "bbb", 3) == 0);

	/* Replacement at every empty match inserts the text between the
	 * carried-forward bytes. */
	strcpy(buf, "bbb");
	s = buf;
	sz = 3;
	cap = sizeof buf;
	assert(jstr_re_rplcall_backref_len_exec(&re, &s, &sz, &cap, "X", 1, 0, 2) == 4);
	assert(sz == 7);
	assert(memcmp(s, "XbXbXbX", 7) == 0);

	jstr_re_free(&re);
	return EXIT_SUCCESS;
}
