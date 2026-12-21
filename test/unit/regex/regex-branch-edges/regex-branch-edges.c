/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Remaining branch edges in the regex helpers:
 *  - jstr_re_exec_len() with no match slots / NULL pmatch window,
 *  - jstr_re_err() when vfprintf() writes nothing (returns -1),
 *  - an out-of-range backreference in the rplcn backref helper,
 *  - an empty replacement string in the rplcn replace helper. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <regex.h>
#include <stddef.h>
#include <string.h>

#include "jstr.h"
#include "regex.h"

int
main(void)
{
	jstr_re_ty re = JSTR_INIT;
	assert(jstr_re_comp(&re, "a", 0) == JSTR_RE_RET_NOERROR);

	/* exec_len: no match slots, a NULL pmatch with nmatch > 0, and the
	 * empty-subject shortcut. */
	{
		regmatch_t rm;
		regmatch_t *nullpm = NULL;
		assert(jstr_re_exec_len(&re, "a", 1, 1, &rm, 0) == JSTR_RE_RET_NOERROR);
		assert(rm.rm_so == 0 && rm.rm_eo == 1);
		assert(jstr_re_exec_len(&re, "a", 1, 0, NULL, 0) == JSTR_RE_RET_NOERROR);
		assert(jstr_re_exec_len(&re, "a", 1, 1, nullpm, 0) == JSTR_RE_RET_NOERROR);
		assert(jstr_re_exec_len(&re, "", 0, 0, NULL, 0) == JSTR_RE_RET_NOMATCH);
	}

	/* An empty replacement removes every match. */
	{
		char buf[16];
		strcpy(buf, "aaa");
		char *s = buf;
		size_t sz = 3, cap = sizeof buf;
		assert(jstr_re_rplcn_len_from_exec(&re, &s, &sz, &cap, 0, "", 0, 0, 2) == 2);
		assert(sz == 1);
		assert(strcmp(s, "a") == 0);
	}

	/* A backslash that does not start a valid backreference falls back to a
	 * literal replacement (the non-backref copy path). */
	{
		char buf[16];
		strcpy(buf, "aa");
		char *s = buf;
		size_t sz = 2, cap = sizeof buf;
		assert(jstr_internal_re_rplcn_backref_len_from_exec(&re, &s, &sz, &cap, 0, "\\x", 2, 0, 1, 2, 1) == 2);
		assert(sz == 4);
		assert(memcmp(s, "\\x\\x", 4) == 0);
	}

	/* An empty format makes vfprintf() write nothing, which jstr_re_err
	 * reports as failure. */
	{
		jstr_re_ty bad = JSTR_INIT;
		const jstr_re_ret_ty err = jstr_re_comp(&bad, "\\", JSTR_RE_CF_EXTENDED);
		assert(jstr_re_chkcomp(err));
		assert(jstr_re_err(err, &bad, "") == -1);
		jstr_re_free(&bad);
	}

	jstr_re_free(&re);
	return 0;
}
