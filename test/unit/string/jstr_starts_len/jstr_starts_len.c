/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rigor.h"

static int
ref_starts_len(const void *hs, size_t hs_len, const void *ne, size_t ne_len)
{
	return ne_len <= hs_len && memcmp(hs, ne, ne_len) == 0;
}

int
main(void)
{
	assert(jstr_starts_len("hello", 5, "he", 2));
	assert(!jstr_starts_len("hello", 5, "HE", 2));
	assert(jstr_starts_len("", 0, "", 0));

	/* Prefix longer than the haystack never matches. */
	assert(!jstr_starts_len("he", 2, "hello", 5));
	assert(!jstr_starts_len("", 0, "h", 1));

	/* Full-length and empty-needle cases. */
	assert(jstr_starts_len("hello", 5, "hello", 5));
	assert(jstr_starts_len("hello", 5, "", 0));

	/* Embedded NULs are data. */
	{
		static const char hay[] = { 'a', 0, 'b', 0 };
		assert(jstr_starts_len(hay, sizeof hay, hay, 2));
		assert(jstr_starts_len(hay, sizeof hay, hay, sizeof hay));
		assert(!jstr_starts_len(hay, sizeof hay, "ab", 2));
	}

	/* Property: binary data over boundary-length pairs. */
	unsigned char hs[1025 + 1];
	unsigned char ne[1025 + 1];

	rigor_srand(0xabc123);
	for (size_t hi = 0; hi < RIGOR_NLENS; ++hi) {
		const size_t hl = rigor_lens[hi];
		rigor_fill(hs, hl, 1);
		for (size_t ni = 0; ni < RIGOR_NLENS; ++ni) {
			const size_t nl = rigor_lens[ni];
			if (nl <= hl)
				memcpy(ne, hs, nl);
			else
				rigor_fill(ne, nl, 1);
			RCHECK_EQ(!!jstr_starts_len((const char *)hs, hl, (const char *)ne, nl),
			          ref_starts_len(hs, hl, ne, nl));
			/* Flip one needle byte: must stop matching unless nl == 0. */
			if (nl) {
				ne[nl / 2] ^= 0x5a;
				RCHECK_EQ(!!jstr_starts_len((const char *)hs, hl, (const char *)ne, nl),
				          ref_starts_len(hs, hl, ne, nl));
			}
		}
	}
	return 0;
}
