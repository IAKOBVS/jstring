/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rigor.h"

static size_t
ref_countchr_len(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	size_t cnt = 0;
	for (size_t i = 0; i < n; ++i)
		cnt += p[i] == (unsigned char)c;
	return cnt;
}

int
main(void)
{
	assert(jstr_countchr_len("abac", 'a', 4) == 2);
	assert(jstr_countchr_len("abac", 'z', 4) == 0);
	assert(jstr_countchr_len("", 'a', 0) == 0);

	/* The count is bounded by sz, not by a NUL. */
	assert(jstr_countchr_len("a\0aa", 'a', 4) == 3);
	assert(jstr_countchr_len("aaa", 'a', 2) == 2);
	assert(jstr_countchr_len("aaa", 'a', 0) == 0);

	/* Property: binary data over boundary lengths and unaligned starts. */
	static const int chars[] = { 0, 'a', 'A', 'z', 0x80, 0xFF };
	static const size_t offsets[] = { 0, 1, 3, 7, 8, 15 };
	unsigned char buf[1025 + 16];

	rigor_srand(0xc0ffee);
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t n = rigor_lens[li];
		for (size_t oi = 0; oi < sizeof offsets / sizeof offsets[0]; ++oi) {
			unsigned char *const s = buf + offsets[oi];
			rigor_fill(s, n, 1);
			if (n) {
				s[0] = 'a';
				s[n - 1] = 'a';
				s[n / 2] = 0;
			}
			for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
				const int c = chars[ci];
				RCHECK_EQ(jstr_countchr_len((const char *)s, c, n), ref_countchr_len(s, c, n));
			}
		}
	}
	return 0;
}
