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

#ifdef JSTR_HAVENT_MEMCASECHR_SIMD
#define MEMCASECHR jstr_memcasechr
#else
#define MEMCASECHR jstr_internal_simd_memcasechr
#endif

int
main(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'B', 'z', 0x80, 0xFF };

	assert(MEMCASECHR("abcABC", 'C', 6) == (void *)("abcABC" + 2));
	assert(MEMCASECHR("abcABC", 'd', 6) == NULL);

	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < 64; ++off) {
				unsigned char *s = storage + 128 + off;
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof(chars) / sizeof(chars[0]); ++ci) {
					const int c = chars[ci];
					void *const want = simd_ref_memcasechr(s, c, len);
					void *const got = MEMCASECHR(s, c, len);
					assert(got == want);
					assert(want == NULL || simd_lower(*(unsigned char *)want) == simd_lower((unsigned char)c));
				}
			}
		}
	}
	return EXIT_SUCCESS;
}
