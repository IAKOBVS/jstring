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
	static const int chars[] = { 0, 'a', 'b', 'A', 'B', 'z', 0x80, 0xFF };

	for (size_t off = 0; off < 8; ++off) {
		char *s = (char *)(buf + off);
		for (size_t li = 0; li < MUSL_NLENS; ++li) {
			const size_t n = musl_lens[li];
			for (unsigned pat = 0; pat < 4; ++pat) {
				musl_fill(buf + off, n, pat);
				s[n] = '\0';
				for (size_t ci = 0; ci < sizeof(chars) / sizeof(chars[0]); ++ci) {
					const int c = chars[ci];
					char *const want = musl_ref_strncasechr(s, c, n);
					char *const got = jstr_internal_strncasechr_musl(s, c, n);
					assert(got == want);
					assert(want == NULL || musl_lower((unsigned char)*want) == musl_lower((unsigned char)c));
				}
			}
		}
	}
	return EXIT_SUCCESS;
}
