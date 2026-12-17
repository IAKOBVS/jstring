/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rigor.h"

static void *
ref_memrchr(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	while (n)
		if (p[--n] == (unsigned char)c)
			return (void *)(p + n);
	return NULL;
}

int
main(void)
{
	const char s[] = "abac";
	assert(jstr_memrchr(s, 'a', 4) == s + 2);
	assert(jstr_memrchr(s, 'c', 4) == s + 3);
	assert(jstr_memrchr(s, 'z', 4) == NULL);

	/* n == 0 inspects nothing. */
	assert(jstr_memrchr(s, 'a', 0) == NULL);
	assert(jstr_memrchrnul(s, 'a', 0) == (const void *)s);

	/* memrchrnul falls back to s + n. */
	assert(jstr_memrchrnul(s, 'z', 4) == s + 4);
	assert(jstr_memrchrnul(s, 'b', 4) == s + 1);

	/* Property: binary data over boundary lengths and unaligned starts. */
	static const int chars[] = { 0, 'a', 'A', 'z', 0x80, 0xFF };
	static const size_t offsets[] = { 0, 1, 3, 7, 8, 15 };
	unsigned char buf[1025 + 16];

	rigor_srand(0xfeedface);
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t n = rigor_lens[li];
		for (size_t oi = 0; oi < sizeof offsets / sizeof offsets[0]; ++oi) {
			unsigned char *const base = buf + offsets[oi];
			rigor_fill(base, n, 1);
			if (n) {
				base[0] = 'a';
				base[n / 2] = 'a';
				base[n - 1] = 'a';
			}
			for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
				const int c = chars[ci];
				void *const want = ref_memrchr(base, c, n);
				RCHECK(jstr_memrchr(base, c, n) == want);
				RCHECK(jstr_memrchrnul(base, c, n) == (want ? want : base + n));
			}
		}
	}
	return 0;
}
