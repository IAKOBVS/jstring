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

		const int nc = nl ? (unsigned char)ne[0] : 'a';
		const int nca = nl ? (unsigned char)ne[nl / 2] : 'A';
		const size_t bound = hl ? (hl + nl) % (hl + 1) : 0;

		const void *mr = jstr_memrchr(mhs, nc, hl);
		print_case("memrchr", ci, hl, nl, digest(mhs, hl), digest(ne, nl),
		           mr ? (long long)((const unsigned char *)mr - mhs) : -1, 0, 0, 0);
		const void *mrn = jstr_memrchrnul(mhs, nc, hl);
		print_case("memrchrnul", ci, hl, nl, digest(mhs, hl), digest(ne, nl),
		           (long long)((const unsigned char *)mrn - mhs), 0, 0, 0);

		const void *mc = jstr_memcasechr(hs, nca, hl);
		print_case("memcasechr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           mc ? (long long)((const char *)mc - hs) : -1, 0, 0, 0);
		const char *scn = jstr_strcasechrnul(hs, nc);
		print_case("strcasechrnul", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           (long long)(scn - hs), 0, 0, 0);
		const char *sc = jstr_strcasechr(hs, nc);
		print_case("strcasechr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           sc ? (long long)(sc - hs) : -1, 0, 0, 0);
		const char *sn = jstr_strnchr(hs, nc, bound);
		print_case("strnchr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           sn ? (long long)(sn - hs) : -1, 0, 0, 0);
		const char *snc = jstr_strncasechr(hs, nc, bound);
		print_case("strncasechr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           snc ? (long long)(snc - hs) : -1, 0, 0, 0);

		print_case("countchr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, jstr_countchr_len(hs, nc, hl), 0, 0);
		print_case("count", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, jstr_count_len(hs, hl, ne, nl), 0, 0);

		const void *mrm = jstr_memrmem(mhs, hl, mne, nl);
		print_case("memrmem", ci, hl, nl, digest(mhs, hl), digest(mne, nl),
		           mrm ? (long long)((const unsigned char *)mrm - mhs) : -1, 0, 0, 0);
		const char *srs = jstr_strrstr_len(hs, hl, ne, nl);
		print_case("strrstr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           srs ? (long long)(srs - hs) : -1, 0, 0, 0);
		const char *scs = jstr_strcasestr_len(hs, hl, ne, nl);
		print_case("strcasestr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           scs ? (long long)(scs - hs) : -1, 0, 0, 0);
		const char *sns = jstr_strnstr_len(hs, hl, ne, nl, bound);
		print_case("strnstr", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           sns ? (long long)(sns - hs) : -1, 0, 0, 0);

		print_case("starts", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, 0, 0, !!jstr_starts_len(hs, hl, ne, nl));
		print_case("ends", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, 0, 0, !!jstr_ends_len(hs, hl, ne, nl));

		const char *rp = jstr_mempbrk(hs, "xyz", hl);
		print_case("mempbrk", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           rp ? (long long)(rp - hs) : -1, 0, 0, 0);
		print_case("memspn", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, jstr_memspn(hs, "abc", hl), 0, 0);
		print_case("memcspn", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, jstr_memcspn(hs, "xyz", hl), 0, 0);
		print_case("strrspn", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, jstr_strrspn_len(hs, "abc", hl), 0, 0);
		print_case("strrcspn", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, jstr_strrcspn_len(hs, "xyz", hl), 0, 0);

		char *up = alloc_copy(hs, hl);
		jstr_toupperstr_len(up, hl);
		print_case("upper", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, hl, digest(up, hl), 0);
		free(up);

		char *rev = alloc_copy(hs, hl);
		jstr_rev_len(rev, hl);
		print_case("rev", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           0, hl, digest(rev, hl), 0);
		free(rev);

		char *trim = alloc_copy(hs, hl);
		const char *const tp = jstr_trim_len_p(trim, hl);
		print_case("trim", ci, hl, nl, digest(hs, hl), digest(ne, nl),
		           (long long)(tp - trim), strlen(tp), digest(tp, strlen(tp)), 0);
		free(trim);
	}

	/* Bounded property loop: random lengths and binary data, including
	 * needles copied out of the haystack so hits land at odd offsets. */
	for (size_t it = 0; it < 128; ++it) {
		const size_t hl = (size_t)(rnd() % (DIFF_MAX_LEN + 1));
		const size_t nl = (size_t)(rnd() % (DIFF_MAX_LEN + 1));
		unsigned char rhs[DIFF_MAX_LEN + 1];
		unsigned char rne[DIFF_MAX_LEN + 1];
		for (size_t i = 0; i < hl; ++i)
			rhs[i] = (unsigned char)('a' + rnd() % 26);
		for (size_t i = 0; i < nl; ++i)
			rne[i] = (unsigned char)('a' + rnd() % 26);
		if (nl && nl <= hl && (it & 1))
			memcpy(rne, rhs + (rnd() % (hl - nl + 1)), nl);
		const int rc = nl ? rne[0] : 'q';

		const void *a1 = jstr_memmem(rhs, hl, rne, nl);
		print_case("r_memmem", it, hl, nl, digest(rhs, hl), digest(rne, nl),
		           a1 ? (long long)((const unsigned char *)a1 - rhs) : -1, 0, 0, 0);
		const void *a2 = jstr_memrchr(rhs, rc, hl);
		print_case("r_memrchr", it, hl, nl, digest(rhs, hl), digest(rne, nl),
		           a2 ? (long long)((const unsigned char *)a2 - rhs) : -1, 0, 0, 0);
		const void *a3 = jstr_memcasechr(rhs, rc, hl);
		print_case("r_memcasechr", it, hl, nl, digest(rhs, hl), digest(rne, nl),
		           a3 ? (long long)((const unsigned char *)a3 - rhs) : -1, 0, 0, 0);
		const char *a4 = jstr_strstr_len((const char *)rhs, hl, (const char *)rne, nl);
		print_case("r_strstr", it, hl, nl, digest(rhs, hl), digest(rne, nl),
		           a4 ? (long long)(a4 - (const char *)rhs) : -1, 0, 0, 0);
		print_case("r_count", it, hl, nl, digest(rhs, hl), digest(rne, nl),
		           0, jstr_count_len((const char *)rhs, hl, (const char *)rne, nl), 0, 0);
	}

	return EXIT_SUCCESS;
}
