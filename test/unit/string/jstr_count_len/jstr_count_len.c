/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rigor.h"

/* Non-overlapping count: after a hit, scanning resumes past the needle. */
static size_t
ref_count_len(const void *s, size_t sz, const void *find, size_t find_len)
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char *f = (const unsigned char *)find;
	size_t cnt = 0;
	if (find_len == 0)
		return 0;
	for (size_t i = 0; i + find_len <= sz;) {
		if (memcmp(p + i, f, find_len) == 0) {
			++cnt;
			i += find_len;
		} else {
			++i;
		}
	}
	return cnt;
}

int
main(void)
{
	assert(jstr_count_len("abcabc", 6, "abc", 3) == 2);
	assert(jstr_count_len("abcabc", 6, "xyz", 3) == 0);
	assert(jstr_count_len("", 0, "abc", 3) == 0);

	/* Empty needle counts nothing. */
	assert(jstr_count_len("abc", 3, "", 0) == 0);

	/* Overlapping occurrences are counted once (non-overlapping). */
	assert(jstr_count_len("aaaa", 4, "aa", 2) == 2);
	assert(jstr_count_len("aaaaa", 5, "aa", 2) == 2);

	/* Count is bounded by sz. */
	assert(jstr_count_len("abcabc", 4, "abc", 3) == 1);
	assert(jstr_count_len("abcabc", 2, "abc", 3) == 0);

	/* Embedded NULs are data. */
	{
		static const char hay[] = { 'a', 0, 'a', 0, 'a', 0 };
		static const char ne[] = { 'a', 0 };
		assert(jstr_count_len(hay, sizeof hay, ne, sizeof ne) == 3);
	}

	/* Property: binary data over boundary-length pairs. */
	unsigned char hs[1025 + 1];
	unsigned char ne[1025 + 1];

	rigor_srand(0xdeadbeef);
	for (size_t hi = 0; hi < RIGOR_NLENS; ++hi) {
		const size_t hl = rigor_lens[hi];
		rigor_fill(hs, hl, 1);
		for (size_t ni = 0; ni < RIGOR_NLENS; ++ni) {
			const size_t nl = rigor_lens[ni];
			if (nl && nl <= hl) {
				const size_t at = (hi * 5 + ni * 11) % (hl - nl + 1);
				memcpy(ne, hs + at, nl);
			} else {
				rigor_fill(ne, nl, 1);
			}
			RCHECK_EQ(jstr_count_len((const char *)hs, hl, (const char *)ne, nl),
			          ref_count_len(hs, hl, ne, nl));
		}
	}
	return 0;
}
