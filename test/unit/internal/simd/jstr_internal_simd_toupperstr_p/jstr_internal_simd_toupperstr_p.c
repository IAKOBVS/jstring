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
	unsigned char storage[2064], expect[2064];

	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < 64; ++off) {
				unsigned char *s = storage + 128 + off;
				simd_fill(s, len, pat);
				memcpy(expect, storage, sizeof storage);
				unsigned char *const ebase = expect + 128 + off;
				unsigned char *e = ebase;
				for (; *e; ++e)
					*e = simd_upper(*e);
				char *const got = jstr_internal_simd_toupperstr_p((char *)s);
				assert((size_t)(got - (char *)s) == (size_t)(e - ebase));
				assert(!memcmp(storage, expect, sizeof storage));
			}
		}
	}
	return EXIT_SUCCESS;
}
