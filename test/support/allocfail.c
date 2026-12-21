/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Counting allocator stubs for the test-only allocation-failure harness.
 *
 * This file is compiled WITHOUT allocfail-redirect.h, so its calls to the real
 * allocator are not redirected. scripts/coverage links these stubs into
 * libjstr.so when JSTR_ALLOCFAIL=1; library code compiled with the redirect
 * header calls them instead of libc. By default they delegate to the real
 * allocator, so the whole existing test suite runs unchanged. */

#include <errno.h>
#include <stddef.h>
#include <stdlib.h>

static unsigned long alloc_calls;
static unsigned long alloc_fail_after;
static int alloc_fail_armed;

void
jstr_test_alloc_fail_after(unsigned long n)
{
	alloc_fail_after = n;
	alloc_fail_armed = 1;
}

void
jstr_test_alloc_reset(void)
{
	alloc_fail_after = 0;
	alloc_fail_armed = 0;
}

unsigned long
jstr_test_alloc_calls(void)
{
	return alloc_calls;
}

static int
jstr_test_alloc_fails(void)
{
	++alloc_calls;
	if (!alloc_fail_armed)
		return 0;
	if (alloc_fail_after > 0) {
		--alloc_fail_after;
		return 0;
	}
	alloc_fail_armed = 0;
	return 1;
}

void *
jstr_test_malloc(size_t n)
{
	if (jstr_test_alloc_fails()) {
		errno = ENOMEM;
		return NULL;
	}
	return malloc(n);
}

void *
jstr_test_calloc(size_t n, size_t size)
{
	if (jstr_test_alloc_fails()) {
		errno = ENOMEM;
		return NULL;
	}
	return calloc(n, size);
}

void *
jstr_test_realloc(void *ptr, size_t n)
{
	if (jstr_test_alloc_fails()) {
		errno = ENOMEM;
		return NULL;
	}
	return realloc(ptr, n);
}

void *
jstr_test_reallocarray(void *ptr, size_t n, size_t size)
{
	if (jstr_test_alloc_fails()) {
		errno = ENOMEM;
		return NULL;
	}
	if (size != 0 && n > (size_t)-1 / size) {
		errno = ENOMEM;
		return NULL;
	}
	return realloc(ptr, n * size);
}
