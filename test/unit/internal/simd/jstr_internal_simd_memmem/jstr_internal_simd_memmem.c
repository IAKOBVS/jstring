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

#ifdef JSTR_HAVENT_MEMMEM_SIMD
#define MEMMEM jstr_memmem
#else
#define MEMMEM jstr_internal_simd_memmem
#endif

int
main(void)
{
	unsigned char hs[2064], ne[80];
	static const size_t needle_lens[] = { 0, 1, 2, 3, 7, 16, 32 };

	assert(MEMMEM("hello world", 11, "world", 5) == (void *)("hello world" + 6));
	assert(MEMMEM("hello", 5, "", 0) == (void *)"hello");

	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t hl = rigor_lens[li];
		if (!JSTR_TEST_SLOW && hl > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			simd_fill(hs, hl, pat);
			for (size_t ni = 0; ni < sizeof(needle_lens) / sizeof(needle_lens[0]); ++ni) {
				const size_t nl = needle_lens[ni];
				simd_fill(ne, nl, pat + 1);
				if (nl && nl <= hl)
					memcpy(ne, hs + (hl - nl) / 2, nl);
				void *const want = simd_ref_memmem(hs, hl, ne, nl);
				void *const got = MEMMEM(hs, hl, ne, nl);
				assert(got == want);
				assert(got == NULL || (size_t)((unsigned char *)got - hs) + nl <= hl);
			}
		}
	}
	return EXIT_SUCCESS;
}
