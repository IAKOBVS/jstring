/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rigor.h"

/* Reference: first byte equal to tolower(c) or toupper(c) within n bytes. */
static void *
ref_memcasechr(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char lo = (unsigned char)jstr_tolower(c);
	const unsigned char up = (unsigned char)jstr_toupper(c);
	for (size_t i = 0; i < n; ++i)
		if (p[i] == lo || p[i] == up)
			return (void *)(p + i);
	return NULL;
}

int
main(void)
{
	const char s[] = "aBcD";
	assert(jstr_memcasechr(s, 'b', 4) == s + 1);
	assert(jstr_memcasechr(s, 'd', 4) == s + 3);
	assert(jstr_memcasechr(s, 'z', 4) == NULL);

	/* n == 0 must not inspect the buffer. */
	assert(jstr_memcasechr(s, 'a', 0) == NULL);

	/* Non-alpha bytes compare exactly. */
	assert(jstr_memcasechr("x1y", '1', 3) == (const char *)"x1y" + 1);
	assert(jstr_memcasechr("x1y", '1' + 256, 3) == (const char *)"x1y" + 1);

	/* Property: match the reference over boundary lengths, unaligned
	 * offsets, binary data (including NUL and high bytes), and both
	 * letter cases. */
	static const int chars[] = { 'a', 'A', 'm', 'M', 'z', 'Z', '0', 0x80, 0xFF, 0 };
	static const size_t offsets[] = { 0, 1, 3, 7, 8, 15 };
	unsigned char buf[1025 + 16];

	rigor_srand(0x5eed1234);
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t n = rigor_lens[li];
		for (size_t oi = 0; oi < sizeof offsets / sizeof offsets[0]; ++oi) {
			unsigned char *const base = buf + offsets[oi];
			rigor_fill(base, n, 1);
			/* Force matches at the first, middle and last byte so the
			 * SIMD tail and scalar prologue see hits at the edges. */
			if (n) {
				base[0] = 'A';
				base[n - 1] = 'a';
				base[n / 2] = 'M';
			}
			for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
				const int c = chars[ci];
				void *const want = ref_memcasechr(base, c, n);
				void *const got = jstr_memcasechr(base, c, n);
				RCHECK(got == want);
			}
		}
	}
	return 0;
}
