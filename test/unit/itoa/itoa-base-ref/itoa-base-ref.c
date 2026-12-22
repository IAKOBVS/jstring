/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com>
 *
 * Every documented base (2..36) of jstr_ulltoa_p() and jstr_lltoa_p() is
 * checked against an independent reference converter, including the return
 * pointer (it must point at the terminating NUL). */

#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <string.h>

#include "jstr.h"

static char *
ref_ulltoa(unsigned long long n, char *buf, unsigned int base)
{
	static const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
	char tmp[64];
	size_t i = 0;
	do {
		tmp[i++] = digits[n % base];
		n /= base;
	} while (n);
	while (i)
		*buf++ = tmp[--i];
	*buf = '\0';
	return buf;
}

static char *
ref_lltoa(long long n, char *buf, unsigned int base)
{
	unsigned long long u;
	if (n < 0) {
		*buf++ = '-';
		u = (unsigned long long)0 - (unsigned long long)n;
	} else {
		u = (unsigned long long)n;
	}
	return ref_ulltoa(u, buf, base);
}

int
main(void)
{
	static const unsigned long long uvalues[] = {
		0ULL, 1ULL, 2ULL, 9ULL, 10ULL, 35ULL, 36ULL, 37ULL,
		12345ULL, 0xFFFFFFFFULL, 0x8000000000000000ULL, ULLONG_MAX,
	};
	static const long long values[] = {
		0LL, 1LL, -1LL, 9LL, -9LL, 12345LL, -12345LL, LLONG_MAX, LLONG_MIN,
	};
	char got[128], want[128];
	unsigned long long x = 0x9E3779B97F4A7C15ULL;

	for (unsigned int base = 2; base <= 36; ++base) {
		for (size_t i = 0; i < sizeof uvalues / sizeof uvalues[0]; ++i) {
			memset(got, 0xAA, sizeof got);
			char *end = jstr_ulltoa_p(uvalues[i], got, base);
			char *ref_end = ref_ulltoa(uvalues[i], want, base);
			assert(strcmp(got, want) == 0);
			assert(*end == '\0');
			assert(end == got + (ref_end - want));
		}
		for (size_t i = 0; i < sizeof values / sizeof values[0]; ++i) {
			memset(got, 0xAA, sizeof got);
			char *end = jstr_lltoa_p(values[i], got, base);
			char *ref_end = ref_lltoa(values[i], want, base);
			assert(strcmp(got, want) == 0);
			assert(*end == '\0');
			assert(end == got + (ref_end - want));
		}
		for (int k = 0; k < 64; ++k) {
			x = x * 6364136223846793005ULL + 1442695040888963407ULL;
			memset(got, 0xAA, sizeof got);
			char *end = jstr_ulltoa_p(x, got, base);
			char *ref_end = ref_ulltoa(x, want, base);
			assert(strcmp(got, want) == 0);
			assert(*end == '\0');
			assert(end == got + (ref_end - want));
		}
	}
	return 0;
}
