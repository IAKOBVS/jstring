/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Control API for the test-only allocation-failure harness.
 *
 * The harness is enabled by building/running coverage with JSTR_ALLOCFAIL=1
 * (see scripts/coverage): library allocator calls are redirected to counting
 * stubs and these control functions are exported from libjstr.so. In a normal
 * build the symbols do not exist, so they are declared weak and tests skip
 * themselves when the harness is absent. */

#ifndef JSTR_TEST_ALLOCFAIL_H
#define JSTR_TEST_ALLOCFAIL_H

#if defined(__GNUC__) || defined(__clang__)
#	define JSTR_TEST_ALLOCFAIL_WEAK __attribute__((weak))
#else
#	define JSTR_TEST_ALLOCFAIL_WEAK
#endif

/* Fail the n-th redirected allocation from now on (0 = the very next one).
 * The failure is one-shot: after it fires the harness disarms itself. */
void
jstr_test_alloc_fail_after(unsigned long n) JSTR_TEST_ALLOCFAIL_WEAK;
/* Disarm the harness and stop counting failures. */
void
jstr_test_alloc_reset(void) JSTR_TEST_ALLOCFAIL_WEAK;
/* Total number of redirected allocation calls in this process. */
unsigned long
jstr_test_alloc_calls(void) JSTR_TEST_ALLOCFAIL_WEAK;

static inline int
jstr_test_allocfail_enabled(void)
{
	return jstr_test_alloc_fail_after != 0;
}

#endif /* JSTR_TEST_ALLOCFAIL_H */
