/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "test.h"

/* Instantiate a private copy of the vendored Two-Way helpers so the internal
 * contract can be tested directly (the public API dispatches empty needles
 * elsewhere). */
#define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_test_twoway
#include "internal/musl/twoway.h"

int
main(void)
{
	jstr_internal_twoway_ty t;
	const unsigned char hs[] = "abcabc";
	const unsigned char ne[] = "abc";
	const unsigned char empty[] = "";

	jstr_test_twoway_comp(&t, ne, sizeof(ne) - 1);
	assert(jstr_test_twoway_exec(&t, hs, sizeof(hs) - 1, ne, sizeof(ne) - 1) == (char *)hs);

	/* Empty needle: the executor must return the haystack instead of
	 * reading hs[-1] and looping forever. */
	jstr_test_twoway_comp(&t, empty, 0);
	assert(jstr_test_twoway_exec(&t, hs, sizeof(hs) - 1, empty, 0) == (char *)hs);

	return EXIT_SUCCESS;
}
