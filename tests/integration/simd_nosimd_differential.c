/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

#define DIFF_MAX_LEN 129

static unsigned long long rng_state = 0x9e3779b97f4a7c15ULL;

static unsigned int
rnd(void)
{
	rng_state ^= rng_state << 13;
	rng_state ^= rng_state >> 7;
	rng_state ^= rng_state << 17;
	return (unsigned int)(rng_state >> 32);
}

static uint64_t
digest(const void *p, size_t n)
{
	const unsigned char *const b = (const unsigned char *)p;
	uint64_t h = 1469598103934665603ULL;
	if (!b)
		return h;
	for (size_t i = 0; i < n; ++i) {
		h ^= b[i];
		h *= 1099511628211ULL;
	}
	return h;
}

static void
print_case(const char *op, size_t ci, size_t hl, size_t nl, uint64_t hd, uint64_t nd, long long off, size_t out_len, uint64_t od, int rc)
{
	printf("%s ci=%zu hl=%zu nl=%zu hs=%016llx ne=%016llx off=%lld outlen=%zu out=%016llx rc=%d\n",
	       op, ci, hl, nl,
	       (unsigned long long)hd, (unsigned long long)nd,
	       off, out_len, (unsigned long long)od, rc);
}

static char *
alloc_copy(const void *src, size_t n)
{
	char *p = (char *)malloc(n + 1);
	if (!p)
		abort();
	memcpy(p, src, n);
	p[n] = '\0';
	return p;
}

int
main(void)
{
	static const size_t lens[] = {0, 1, 2, 3, 7, 8, 15, 16, 31, 32, 63, 64, 65, 127, 128, 129};
	static const char alpha[] = "abcABCxyz";
	static const unsigned char bin[] = {0x00, 0x41, 0x61, 0xFF};

	for (size_t ci = 0; ci < sizeof lens / sizeof lens[0]; ++ci) {
		const size_t hl = lens[ci];
		const size_t nl = lens[(ci + 5) % (sizeof lens / sizeof lens[0])];
		char hs[DIFF_MAX_LEN + 1];
		char ne[DIFF_MAX_LEN + 1];

		for (size_t i = 0; i < hl; ++i)
			hs[i] = alpha[rnd() % (sizeof alpha - 1)];
		hs[hl] = '\0';
		for (size_t i = 0; i < nl; ++i)
			ne[i] = alpha[rnd() % (sizeof alpha - 1)];
		ne[nl] = '\0';
		if (nl && nl <= hl)
			memcpy(ne, hs + (hl - nl) / 2, nl);

		const int c = (ci & 1) ? 'a' : 'Q';
		const char *const cf = jstr_strchrnul(hs, c);
		print_case("chrnul", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           cf ? (long long)(cf - hs) : -1, 0, 0, 0);

		const char *const sf = jstr_strstr_len(hs, hl, ne, nl);
		print_case("strstr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           sf ? (long long)(sf - hs) : -1, 0, 0, 0);

		unsigned char mhs[DIFF_MAX_LEN + 1];
		unsigned char mne[DIFF_MAX_LEN + 1];
		for (size_t i = 0; i < hl; ++i)
			mhs[i] = bin[rnd() % (sizeof bin)];
		for (size_t i = 0; i < nl; ++i)
			mne[i] = bin[rnd() % (sizeof bin)];
		if (nl && nl <= hl)
			memcpy(mne, mhs + (hl - nl) / 2, nl);
		const void *const mf = jstr_memmem(mhs, hl, mne, nl);
		print_case("memmem", ci, hl, nl, digest(mhs, hl), digest(mne, nl),
		           mf ? (long long)((const unsigned char *)mf - mhs) : -1, 0, 0, 0);

		char *s = NULL;
		size_t sz = 0, cap = 0;
		int rc = jstr_append_len(&s, &sz, &cap, hs, hl);
		print_case("append", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, sz, digest(s, sz), rc);
		free(s);

		s = NULL;
		sz = 0;
		cap = 0;
		jstr_cat_arg_ty args[2];
		args[0].ptr = hs;
		args[0].size = hl;
		args[1].ptr = ne;
		args[1].size = nl;
		rc = jstr_cat(&s, &sz, &cap, args, 2);
		print_case("cat", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, sz, digest(s, sz), rc);
		free(s);

		char *lower = alloc_copy(hs, hl);
		jstr_tolowerstr_len(lower, hl);
		print_case("lower", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, hl, digest(lower, hl), 0);
		free(lower);

		char *rm = alloc_copy(hs, hl);
		sz = hl;
		cap = hl + 1;
		rc = (int)jstr_rmchr_len(rm, &sz, c);
		print_case("rmchr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, sz, digest(rm, sz), rc);
		free(rm);

		char *rplc = alloc_copy(hs, hl);
		jstr_rplcallchr_len(rplc, hl, (char)c, 'Z');
		print_case("rplc", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, hl, digest(rplc, hl), 0);
		free(rplc);
	}

	return EXIT_SUCCESS;
}
