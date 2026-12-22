/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* jstr_re_match_len must compile and work when the platform's <regex.h>
 * has no REG_STARTEND extension (e.g. musl): include the system header
 * first, drop the macro, then compile the implementation. */

#define _POSIX_C_SOURCE 200809L

#include <assert.h>
#include <regex.h>
#include <string.h>

#undef REG_STARTEND

#include "jstr.h"
#include "regex.h"

int
main(void)
{
	jstr_re_ty re;
	memset(&re, 0, sizeof re);
	assert(jstr_re_comp(&re, "abc", 0) == JSTR_RE_RET_NOERROR);
	assert(jstr_re_match_len(&re, "abcdef", 3, 0) == JSTR_RE_RET_NOERROR);
	assert(jstr_re_match_len(&re, "xyz", 3, 0) == JSTR_RE_RET_NOMATCH);
	jstr_re_free(&re);
	return 0;
}
