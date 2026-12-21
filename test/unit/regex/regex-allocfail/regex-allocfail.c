/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Reserve failures in the regex replace helpers, forced through the test-only
 * allocation-failure harness (scripts/coverage with JSTR_ALLOCFAIL=1): the
 * single-replacement reserve and the scratch reserve of the backreference
 * path. The test skips itself when the harness is not built in. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"
#include "regex.h"
#include "allocfail.h"

int
main(void)
{
	if (!jstr_test_allocfail_enabled())
		return EXIT_SUCCESS;

	jstr_re_ty re = JSTR_INIT;
	assert(jstr_re_comp(&re, "a", 0) == JSTR_RE_RET_NOERROR);

	/* jstr_re_rplc_len_from_exec: jstr_rplcat_len reserve failure. */
	{
		char *s = malloc(8);
		size_t sz = 3, cap = 8;
		assert(s);
		strcpy(s, "aaa");
		jstr_test_alloc_fail_after(0);
		assert(jstr_re_rplc_len_from_exec(&re, &s, &sz, &cap, 0, "0123456789", 10, 0) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		assert(sz == 3 && cap == 8 && memcmp(s, "aaa", 4) == 0);
		jstr_test_alloc_reset();
		free(s);
	}

	/* jstr_re_rplcn_backref_len_from_exec: scratch reserve failure. */
	{
		char *s = malloc(8);
		size_t sz = 4, cap = 8;
		assert(s);
		strcpy(s, "aaaa");
		jstr_test_alloc_fail_after(0);
		assert(jstr_re_rplcn_backref_len_from_exec(&re, &s, &sz, &cap, 0, "b", 1, 0, 1, 2) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		assert(sz == 4 && cap == 8 && memcmp(s, "aaaa", 5) == 0);
		jstr_test_alloc_reset();
		free(s);
	}

	jstr_re_free(&re);
	return EXIT_SUCCESS;
}
