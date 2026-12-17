/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "test.h"
#include "internal/musl/stdstring.h"
#include "internal/musl/rigor_musl.h"

int
main(void)
{
	unsigned char buf[160];
	static const char *const sets[] = { "", "a", "aA", "abABzZ0~", "\x80\xff" };

	for (size_t off = 0; off < 8; ++off) {
		unsigned char *s = buf + off;
		for (size_t li = 0; li < MUSL_NLENS; ++li) {
			const size_t n = musl_lens[li];
			for (unsigned pat = 0; pat < 4; ++pat) {
				musl_fill(s, n, pat);
				for (size_t si = 0; si < sizeof(sets) / sizeof(sets[0]); ++si) {
					assert(jstr_internal_memrcspn_musl(s, sets[si], n) == musl_ref_memrcspn(s, sets[si], n));
				}
			}
		}
	}
	return EXIT_SUCCESS;
}
