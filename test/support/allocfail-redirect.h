/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Test-only allocator redirect for the allocation-failure harness.
 *
 * scripts/coverage force-includes this header (-include) when it builds the
 * library objects with JSTR_ALLOCFAIL=1. Every malloc/calloc/realloc/
 * reallocarray call in the library headers is then routed to the counting
 * stubs in allocfail.c, whose failure point is controlled by the tests via
 * jstr_test_alloc_fail_after(). Production sources are not modified.
 *
 * <stdlib.h> is included before the macros are defined so the macros only
 * affect library code, not the libc declarations. */

#ifndef JSTR_TEST_ALLOCFAIL_REDIRECT_H
#define JSTR_TEST_ALLOCFAIL_REDIRECT_H

#include <stddef.h>
#include <stdlib.h>

void *
jstr_test_malloc(size_t n);
void *
jstr_test_calloc(size_t n, size_t size);
void *
jstr_test_realloc(void *ptr, size_t n);
void *
jstr_test_reallocarray(void *ptr, size_t n, size_t size);

#define malloc       jstr_test_malloc
#define calloc       jstr_test_calloc
#define realloc      jstr_test_realloc
#define reallocarray jstr_test_reallocarray

#endif /* JSTR_TEST_ALLOCFAIL_REDIRECT_H */
