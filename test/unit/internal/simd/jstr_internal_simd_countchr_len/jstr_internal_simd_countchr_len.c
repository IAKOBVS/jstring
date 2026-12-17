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

#ifdef JSTR_HAVENT_COUNTCHR_LEN_SIMD
#define COUNTCHR_LEN jstr_countchr_len
#else
#define COUNTCHR_LEN jstr_internal_simd_countchr_len
#endif

int
main(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'z', 0x80, 0xFF };

	assert(COUNTCHR_LEN("abac\0x", 'a', 6) == 2);
	assert(COUNTCHR_LEN("abac", 'a', 0) == 0);

	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < 64; ++off) {
				unsigned char *s = storage + 128 + off;
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof(chars) / sizeof(chars[0]); ++ci)
					assert(COUNTCHR_LEN(s, chars[ci], len) == simd_ref_countchr_len(s, chars[ci], len));
			}
		}
	}
	return EXIT_SUCCESS;
}
