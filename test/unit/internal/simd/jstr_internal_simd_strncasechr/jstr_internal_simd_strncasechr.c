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

#ifdef JSTR_HAVENT_STRNCASECHR_SIMD
#define STRNCASECHR jstr_strncasechr
#else
#define STRNCASECHR jstr_internal_simd_strncasechr
#endif

int
main(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'B', 'c', 'z', 0x80, 0xFF };

	assert(STRNCASECHR("abcABC", 'B', 1) == NULL);
	assert(STRNCASECHR("abcABC", 'B', 6) == (void *)("abcABC" + 1));

	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < 64; ++off) {
				unsigned char *s = storage + 128 + off;
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof(chars) / sizeof(chars[0]); ++ci) {
					const size_t ns[] = { 0, 1, len / 2, len, len + 1, 99 };
					for (size_t ni = 0; ni < sizeof ns / sizeof ns[0]; ++ni) {
						const size_t n = ns[ni];
						char *const want = simd_ref_strncasechr((const char *)s, chars[ci], n);
						char *const got = STRNCASECHR((const char *)s, chars[ci], n);
						assert(got == want);
						assert(want == NULL || simd_lower((unsigned char)*want) == simd_lower((unsigned char)chars[ci]));
					}
				}
			}
		}
	}
	return EXIT_SUCCESS;
}
