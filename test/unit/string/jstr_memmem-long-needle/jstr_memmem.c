/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include "rigor.h"

static void *
ref_memmem(const unsigned char *hs, size_t hs_len, const unsigned char *ne, size_t ne_len)
{
	if (ne_len == 0)
		return (void *)hs;
	if (hs_len < ne_len)
		return NULL;
	for (size_t i = 0; i + ne_len <= hs_len; ++i)
		if (hs[i] == ne[0] && memcmp(hs + i, ne, ne_len) == 0)
			return (void *)(hs + i);
	return NULL;
}

int
main(void)
{
	/* Lengths straddling the SSE2/AVX2/AVX-512 widths: every call is long
	 * enough for the Two-Way path on at least one variant, and the largest
	 * ones always reach the combined compile+execute wrapper. */
	static const size_t ne_lens[] = { 17, 31, 32, 33, 63, 64, 65, 80 };
	static const unsigned char pat[] = "abcab";
	unsigned char ne[128];
	unsigned char hs[256];

	for (size_t li = 0; li < sizeof(ne_lens) / sizeof(ne_lens[0]); ++li) {
		const size_t nl = ne_lens[li];
		const size_t at = 7;
		const size_t tail = 11;
		const size_t hl = at + nl + tail;

		for (size_t i = 0; i < nl; ++i)
			ne[i] = pat[i % (sizeof(pat) - 1)];
		memset(hs, 'z', at);
		memcpy(hs + at, ne, nl);
		memset(hs + at + nl, 'z', tail);

		RCHECK(jstr_memmem(hs, hl, ne, nl) == hs + at);

		/* Flip the last byte so the hit usually disappears; whatever the
		 * periodic pattern does, the reference decides the expected result. */
		ne[nl - 1] = (unsigned char)(ne[nl - 1] == 'a' ? 'b' : 'a');
		RCHECK(jstr_memmem(hs, hl, ne, nl) == ref_memmem(hs, hl, ne, nl));
	}
	return 0;
}
