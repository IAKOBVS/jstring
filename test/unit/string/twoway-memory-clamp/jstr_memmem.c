/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include "rigor.h"

/*
 * Periodic needle: "ccaab" repeated 16 times followed by 'c' (length 81).
 * Compiling it leaves _memory0 = 76 and _global_period = 5.  The haystack
 * matches the needle's whole right half but differs at index 1, so the
 * left-half comparison fails with memory still zero; the next iteration
 * advances by the period and sets memory.  At the following iteration the
 * last-byte shift is smaller than memory, which is exactly the clamp branch
 * (k = memory) in include/internal/musl/twoway.h.
 *
 * The needle is longer than every SIMD width, so jstr_memmem dispatches to
 * the vendored Two-Way implementation rather than the vector path.
 */
static const char ne[] = "ccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabc";
static const char hs_nomatch[] = "caaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabcabaab";
static const char hs_match[] = "caaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabcabaab"
                              "ccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabccaabc";

int
main(void)
{
	/* Clamp taken, then the search runs off the end without a match. */
	RCHECK(jstr_memmem(hs_nomatch, sizeof(hs_nomatch) - 1, ne, sizeof(ne) - 1) == NULL);
	/* Clamp taken on the first window, then the needle is found later. */
	RCHECK(jstr_memmem(hs_match, sizeof(hs_match) - 1, ne, sizeof(ne) - 1) == hs_match + (sizeof(hs_nomatch) - 1));
	return 0;
}
