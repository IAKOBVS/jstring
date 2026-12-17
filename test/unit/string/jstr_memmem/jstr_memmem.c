/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rigor.h"

/* Reference: leftmost occurrence, empty needle matches at hs. */
static void *
ref_memmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len)
{
	const unsigned char *h = (const unsigned char *)hs;
	const unsigned char *n = (const unsigned char *)ne;
	if (ne_len == 0)
		return (void *)h;
	if (hs_len < ne_len)
		return NULL;
	for (size_t i = 0; i + ne_len <= hs_len; ++i)
		if (h[i] == n[0] && memcmp(h + i, n, ne_len) == 0)
			return (void *)(h + i);
	return NULL;
}

int
main(void)
{
	const char *p = (const char *)jstr_memmem("abXcd", 5, "X", 1);
	assert(p && *p == 'X');
	assert(jstr_memmem("abcd", 4, "xyz", 3) == NULL);
	assert(jstr_memmem("aaaa", 4, "", 0) != NULL);

	/* Needle longer than haystack, including by one byte. */
	assert(jstr_memmem("abc", 3, "abcd", 4) == NULL);
	assert(jstr_memmem("", 0, "a", 1) == NULL);

	/* Empty haystack and empty needle: matches at the haystack. */
	assert(jstr_memmem("", 0, "", 0) == (const void *)"");

	/* Needle equal to haystack matches at the start. */
	assert(jstr_memmem("abc", 3, "abc", 3) == (const void *)"abc");

	/* Leftmost occurrence when several overlap. */
	assert(jstr_memmem("abcabcab", 8, "abc", 3) == (const void *)"abcabcab");

	/* Embedded NULs are data, not terminators. */
	{
		static const unsigned char hay[] = { 'a', 'b', 0, 'c', 'd', 0, 'e', 'f' };
		static const unsigned char ne1[] = { 0, 'c', 'd' };
		static const unsigned char ne2[] = { 0, 'e' };
		static const unsigned char ne3[] = { 'f', 0 };
		assert(jstr_memmem(hay, sizeof hay, ne1, sizeof ne1) == hay + 2);
		assert(jstr_memmem(hay, sizeof hay, ne2, sizeof ne2) == hay + 5);
		assert(jstr_memmem(hay, sizeof hay, ne3, sizeof ne3) == NULL);
	}

	/* Property: match the reference over all boundary-length pairs with
	 * binary data. The needle is usually copied out of the haystack at a
	 * rotating position so hits land at the start, middle, and end. */
	unsigned char hs[1025 + 1];
	unsigned char ne[1025 + 1];

	rigor_srand(0x1234abcd);
	for (size_t hi = 0; hi < RIGOR_NLENS; ++hi) {
		const size_t hl = rigor_lens[hi];
		rigor_fill(hs, hl, 1);
		for (size_t ni = 0; ni < RIGOR_NLENS; ++ni) {
			const size_t nl = rigor_lens[ni];
			if (nl && nl <= hl) {
				const size_t at = (hi * 7 + ni * 13) % (hl - nl + 1);
				memcpy(ne, hs + at, nl);
			} else {
				rigor_fill(ne, nl, 1);
			}
			void *const want = ref_memmem(hs, hl, ne, nl);
			void *const got = jstr_memmem(hs, hl, ne, nl);
			RCHECK(got == want);
		}
	}
	return 0;
}
