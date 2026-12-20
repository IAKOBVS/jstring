/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Allocation-failure returns of the duplicating stdstring helpers. The sizes
 * are chosen so that malloc() must fail without the length arithmetic
 * wrapping: SIZE_MAX for memdup, SIZE_MAX - 1 for strdup_len (n + 1 ==
 * SIZE_MAX). */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

#include "jstr.h"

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
	assert(jstr_memdup("x", SIZE_MAX) == NULL);
	assert(jstr_strdup_len("x", SIZE_MAX - 1) == NULL);
	return EXIT_SUCCESS;
}
