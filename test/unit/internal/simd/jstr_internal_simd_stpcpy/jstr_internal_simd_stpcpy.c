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

int
main(void)
{
	unsigned char src[2064], dst[2064];

	assert(jstr_internal_simd_stpcpy((char *)dst, "hello") == (char *)dst + 5);
	assert(!memcmp(dst, "hello\0", 6));

	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < 64; ++off) {
				unsigned char *s = src + 128 + off;
				simd_fill(s, len, pat);
				memset(dst, 0xA5, sizeof dst);
				const size_t slen = strlen((const char *)s);
				char *const got = jstr_internal_simd_stpcpy((char *)dst + 128, (const char *)s);
				assert(got == dst + 128 + slen);
				assert(!memcmp(dst + 128, s, slen + 1));
				assert(dst[127] == 0xA5);
				assert(dst[128 + slen + 1] == 0xA5);
			}
		}
	}
	return EXIT_SUCCESS;
}
