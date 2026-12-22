/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Allocation failures in jstr_insertafterall_len's offsets array, forced
 * through the test-only allocation-failure harness (scripts/coverage with
 * JSTR_ALLOCFAIL=1). jstr_reservealways always reallocates, so the offsets
 * malloc is the second redirected allocation: arm(0) fails the reserve,
 * arm(1) fails the offsets malloc. On either error the size, capacity and
 * contents must be unchanged. The test skips itself when the harness is not
 * built in. */

#define _XOPEN_SOURCE 700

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

	/* find_len >= 2 selects the offsets path; two matches keep cnt > 0. */
	{
		char *s = malloc(64);
		size_t sz = 7, cap = 64;
		assert(s);
		strcpy(s, "aXYbXYc");

		/* Reserve failure. */
		jstr_test_alloc_fail_after(0);
		assert(jstr_insertafterall_len(&s, &sz, &cap, "XY", 2, "Z", 1) == JSTR_RET_ERR);
		assert(sz == 7 && cap == 64 && memcmp(s, "aXYbXYc", 8) == 0);
		jstr_test_alloc_reset();

		/* Offsets allocation failure (the reserve above already succeeded). */
		jstr_test_alloc_fail_after(1);
		assert(jstr_insertafterall_len(&s, &sz, &cap, "XY", 2, "Z", 1) == JSTR_RET_ERR);
		assert(sz == 7 && cap == 64 && memcmp(s, "aXYbXYc", 8) == 0);
		jstr_test_alloc_reset();

		free(s);
	}
	return EXIT_SUCCESS;
}
