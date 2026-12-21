/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Recoverable allocation failures in the in-place replace paths, forced
 * through the test-only allocation-failure harness (scripts/coverage with
 * JSTR_ALLOCFAIL=1): the single-match reserve of rplclast/rplc and the
 * rebuild reserve of rplcn. On failure the buffer, size, and capacity must be
 * unchanged. The test skips itself when the harness is not built in. */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"
#include "replace.h"
#include "allocfail.h"

int
main(void)
{
	if (!jstr_test_allocfail_enabled())
		return EXIT_SUCCESS;

	/* jstr_rplclast_len: jstr_rplcat_len reserve failure. */
	{
		char *s = malloc(8);
		char *const s0 = s;
		size_t sz = 3, cap = 8;
		assert(s);
		strcpy(s, "aaa");
		jstr_test_alloc_fail_after(0);
		assert(jstr_rplclast_len(&s, &sz, &cap, "a", 1, "0123456789", 10) == -1);
		assert(s == s0 && sz == 3 && cap == 8 && memcmp(s, "aaa", 4) == 0);
		jstr_test_alloc_reset();
		free(s);
	}

	/* jstr_rplc_len_exec: jstr_rplcat_len reserve failure. */
	{
		jstr_twoway_ty t;
		char *s = malloc(8);
		char *const s0 = s;
		size_t sz = 3, cap = 8;
		assert(s);
		strcpy(s, "aaa");
		jstr_memmem_comp(&t, "a", 1);
		jstr_test_alloc_fail_after(0);
		assert(jstr_rplc_len_exec(&t, &s, &sz, &cap, "a", 1, "0123456789", 10) == -1);
		assert(s == s0 && sz == 3 && cap == 8 && memcmp(s, "aaa", 4) == 0);
		jstr_test_alloc_reset();
		free(s);
	}

	/* jstr_rplcn_len_from_exec: rebuild scratch reserve failure (more than
	 * one match with a longer replacement). */
	{
		jstr_twoway_ty t;
		char *s = malloc(8);
		char *const s0 = s;
		size_t sz = 4, cap = 8;
		assert(s);
		strcpy(s, "aaaa");
		jstr_memmem_comp(&t, "a", 1);
		jstr_test_alloc_fail_after(0);
		assert(jstr_rplcn_len_from_exec(&t, &s, &sz, &cap, 0, "a", 1, "0123456789", 10, (size_t)-1) == (size_t)-1);
		assert(s == s0 && sz == 4 && cap == 8 && memcmp(s, "aaaa", 5) == 0);
		jstr_test_alloc_reset();
		free(s);
	}

	return EXIT_SUCCESS;
}
