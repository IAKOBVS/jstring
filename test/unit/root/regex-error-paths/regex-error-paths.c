/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Error returns of the regex replace helpers: capacity overflow guards,
 * reserve failures, and in-loop reserve failures. Sizes are chosen so the
 * failing checks run before the buffers are read or written. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#include "jstr.h"
#include "regex.h"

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

int
main(void)
{
	jstr_re_ty re = JSTR_INIT;
	assert(jstr_re_comp(&re, "a", 0) == JSTR_RE_RET_NOERROR);

	/* rplc_len_from_exec: reserve failure after a match. */
	{
		char *s = malloc(8);
		size_t sz = 3, cap = 8;
		assert(s);
		strcpy(s, "aaa");
		assert(jstr_re_rplc_len_from_exec(&re, &s, &sz, &cap, 0, "x", (size_t)1 << 40, 0) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		free(s);
	}

	/* rplcn: *sz * 2 overflow. */
	{
		char *s = malloc(8);
		size_t sz = SIZE_MAX / 2 + 1;
		size_t cap = 8;
		assert(s);
		strcpy(s, "a");
		assert(jstr_re_rplcn_len_from_exec(&re, &s, &sz, &cap, 0, "x", 1, 0, 2) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		free(s);
	}
	/* rplcn: *sz * 2 + 2 overflow. */
	{
		char *s = malloc(8);
		size_t sz = SIZE_MAX / 2;
		size_t cap = 8;
		assert(s);
		strcpy(s, "a");
		assert(jstr_re_rplcn_len_from_exec(&re, &s, &sz, &cap, 0, "x", 1, 0, 2) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		free(s);
	}
	/* rplcn: reserve failure for the scratch region. */
	{
		char *s = malloc(8);
		size_t sz = (size_t)1 << 50;
		size_t cap = 8;
		assert(s);
		strcpy(s, "a");
		assert(jstr_re_rplcn_len_from_exec(&re, &s, &sz, &cap, 0, "x", 1, 0, 2) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		free(s);
	}
	/* rplcn: in-loop needed-size overflow when the replacement is huge. */
	{
		char *s = malloc(8);
		size_t sz = 3;
		size_t cap = 8;
		assert(s);
		strcpy(s, "aaa");
		assert(jstr_re_rplcn_len_from_exec(&re, &s, &sz, &cap, 0, "x", SIZE_MAX, 0, 2) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		free(s);
	}
	/* rplcn: in-loop reserve failure when the replacement is enormous. */
	{
		char *s = malloc(8);
		size_t sz = 3;
		size_t cap = 8;
		assert(s);
		strcpy(s, "aaa");
		assert(jstr_re_rplcn_len_from_exec(&re, &s, &sz, &cap, 0, "x", (size_t)1 << 40, 0, 2) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		free(s);
	}

	/* In-loop NOTBOL helper: a match after a newline (returns 0) and a
	 * match after a non-newline (returns NOTBOL) with REG_NEWLINE. */
	{
		jstr_re_ty nl = JSTR_INIT;
		char *s = malloc(32);
		size_t sz = 3, cap = 32;
		assert(s);
		assert(jstr_re_comp(&nl, "^a", REG_NEWLINE | REG_EXTENDED) == JSTR_RE_RET_NOERROR);
		strcpy(s, "a\na");
		assert(jstr_re_rplcn_len_from_exec(&nl, &s, &sz, &cap, 0, "bbb", 3, 0, 2) == 2);
		assert(sz == 7);
		assert(memcmp(s, "bbb\nbbb", 7) == 0);
		free(s);
		jstr_re_free(&nl);
	}
	{
		jstr_re_ty nl = JSTR_INIT;
		char *s = malloc(32);
		size_t sz = 3, cap = 32;
		assert(s);
		assert(jstr_re_comp(&nl, "a", REG_NEWLINE | REG_EXTENDED) == JSTR_RE_RET_NOERROR);
		strcpy(s, "aaa");
		assert(jstr_re_rplcn_len_from_exec(&nl, &s, &sz, &cap, 0, "bb", 2, 0, 2) == 2);
		assert(sz == 5);
		assert(memcmp(s, "bbbba", 5) == 0);
		free(s);
		jstr_re_free(&nl);
	}

	jstr_re_free(&re);
	return EXIT_SUCCESS;
}
