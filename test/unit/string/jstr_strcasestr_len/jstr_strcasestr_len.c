/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rigor.h"

/* Reference: leftmost match; case-insensitive only when the needle contains
 * an alpha byte (otherwise the implementation falls back to exact memmem). */
static char *
ref_strcasestr_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len)
{
	if (ne_len == 0)
		return (char *)hs;
	if (hs_len < ne_len)
		return NULL;
	int caseless = 0;
	for (size_t i = 0; i < ne_len; ++i)
		if (jstr_isalpha((unsigned char)ne[i])) {
			caseless = 1;
			break;
		}
	for (size_t i = 0; i + ne_len <= hs_len; ++i) {
		size_t k = 0;
		for (; k < ne_len; ++k) {
			const unsigned char a = (unsigned char)hs[i + k];
			const unsigned char b = (unsigned char)ne[k];
			if (caseless ? jstr_tolower(a) != jstr_tolower(b) : a != b)
				break;
		}
		if (k == ne_len)
			return (char *)(hs + i);
	}
	return NULL;
}

int
main(void)
{
	{
		const char *p = jstr_strcasestr_len("hello", 5, "", 0);
		assert(p == (const char *)"hello");
	}
	{
		const char *hs = "hello";
		const char *ne = "HELLO WORLD";
		char *r = jstr_strcasestr_len(hs, 5, ne, 11);
		assert(r == NULL);
	}
	{
		const char *hs = "hello";
		char *r = jstr_strcasestr_len(hs, 5, "", 0);
		assert(r == hs);
	}
	{
		const char *hs = "xxAbCdEfGhIjXx";
		const char *ne = "aBcDeFgHiJ";
		char *r = jstr_strcasestr_len(hs, 14, ne, 10);
		assert(r == hs + 2);
	}
	{
		const char *hs = "anything";
		char *r = jstr_strcasestr_len(hs, 8, "", 0);
		assert(r == hs);
	}
	{
		const char *hs = "xABy";
		char *r = jstr_strcasestr_len(hs, 4, "aB", 2);
		assert(r == hs + 1);
	}
	{
		const char *hs = "xxABCDefghXx";
		char *r = jstr_strcasestr_len(hs, 12, "aBcD", 4);
		assert(r == hs + 2);
	}

	/* Property: leftmost position matches the reference over boundary
	 * lengths for both case-insensitive and exact (non-alpha) needles. */
	static const char alpha[] = "aAbBcCxXyY019";
	char hs[1025 + 1];
	char ne[1025 + 1];

	rigor_srand(0x0ddba11);
	for (size_t hi = 0; hi < RIGOR_NLENS; ++hi) {
		const size_t hl = rigor_lens[hi];
		for (size_t i = 0; i < hl; ++i)
			hs[i] = alpha[rigor_rand() % (sizeof alpha - 1)];
		hs[hl] = '\0';
		for (size_t ni = 0; ni < RIGOR_NLENS; ++ni) {
			const size_t nl = rigor_lens[ni];
			for (size_t i = 0; i < nl; ++i)
				ne[i] = alpha[rigor_rand() % (sizeof alpha - 1)];
			ne[nl] = '\0';
			if (nl && nl <= hl) {
				const size_t at = (hi * 11 + ni * 7) % (hl - nl + 1);
				memcpy(ne, hs + at, nl);
				/* Flip case of a few needle bytes. */
				for (size_t k = 0; k < nl; k += 3)
					ne[k] = (char)jstr_toupper((unsigned char)ne[k]);
			}
			RCHECK(jstr_strcasestr_len(hs, hl, ne, nl) == ref_strcasestr_len(hs, hl, ne, nl));

			/* Exact path: a needle with no alpha bytes. */
			if (nl) {
				for (size_t k = 0; k < nl; ++k)
					ne[k] = (char)('0' + (k % 10));
				RCHECK(jstr_strcasestr_len(hs, hl, ne, nl) == ref_strcasestr_len(hs, hl, ne, nl));
			}
		}
	}
	return 0;
}
