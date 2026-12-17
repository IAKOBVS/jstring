/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "test.h"
#include "rigor.h"
#include "internal/simd.h"
#include "internal/simd/rigor_simd.h"

#ifdef JSTR_HAVENT_COUNTCHR_SIMD
#define COUNTCHR jstr_countchr
#else
#define COUNTCHR jstr_internal_simd_countchr
#endif

int
main(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'z', 0x80, 0xFF };

	assert(COUNTCHR("abacaba", 'a') == 4);
	assert(COUNTCHR("", 'a') == 0);

	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < 64; ++off) {
				unsigned char *s = storage + 128 + off;
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof(chars) / sizeof(chars[0]); ++ci)
					assert(COUNTCHR((const char *)s, chars[ci]) == simd_ref_countchr((const char *)s, chars[ci]));
			}
		}
	}
	return EXIT_SUCCESS;
}
