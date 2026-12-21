/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Non-power-of-two and invalid bases for every itoa entry point:
 *  - the countudigits default case (base not in {2, 8, 10, 16}),
 *  - the base range guard (base < 2 and base > 36) of the safe wrappers,
 *  - signed and thousand-separator variants.
 * The safe wrappers are checked against the independently tested renderers. */

#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <string.h>

#include "jstr.h"

static const unsigned int bases[] = { 3, 5, 36 };

static void
check_unsigned(void)
{
	char buf[128];
	for (size_t i = 0; i < sizeof bases / sizeof bases[0]; ++i) {
		const unsigned int base = bases[i];
		char *s = NULL;
		size_t sz = 0, cap = 0;

		jstr_utoa_p(123456u, buf, base);
		assert(jstr_utoa(&s, &sz, &cap, 123456u, base) == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_ultoa_p(123456789ul, buf, base);
		assert(jstr_ultoa(&s, &sz, &cap, 123456789ul, base) == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_ulltoa_p(1234567890123ull, buf, base);
		assert(jstr_ulltoa(&s, &sz, &cap, 1234567890123ull, base) == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_utoa_thousep_p(123456u, buf, base, ',');
		assert(jstr_utoa_thousep(&s, &sz, &cap, 123456u, base, ',') == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_ultoa_thousep_p(123456789ul, buf, base, '.');
		assert(jstr_ultoa_thousep(&s, &sz, &cap, 123456789ul, base, '.') == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_ulltoa_thousep_p(1234567890123ull, buf, base, '\'');
		assert(jstr_ulltoa_thousep(&s, &sz, &cap, 1234567890123ull, base, '\'') == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);
	}
}

static void
check_signed(void)
{
	char buf[128];
	for (size_t i = 0; i < sizeof bases / sizeof bases[0]; ++i) {
		const unsigned int base = bases[i];
		char *s = NULL;
		size_t sz = 0, cap = 0;

		jstr_itoa_p(-123456, buf, base);
		assert(jstr_itoa(&s, &sz, &cap, -123456, base) == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_ltoa_p(-123456789l, buf, base);
		assert(jstr_ltoa(&s, &sz, &cap, -123456789l, base) == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_lltoa_p(-1234567890123ll, buf, base);
		assert(jstr_lltoa(&s, &sz, &cap, -1234567890123ll, base) == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_itoa_thousep_p(-123456, buf, base, ',');
		assert(jstr_itoa_thousep(&s, &sz, &cap, -123456, base, ',') == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_ltoa_thousep_p(-123456789l, buf, base, '.');
		assert(jstr_ltoa_thousep(&s, &sz, &cap, -123456789l, base, '.') == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);

		jstr_lltoa_thousep_p(-1234567890123ll, buf, base, '\'');
		assert(jstr_lltoa_thousep(&s, &sz, &cap, -1234567890123ll, base, '\'') == JSTR_RET_SUCC);
		assert(strcmp(s, buf) == 0 && sz == strlen(buf));
		jstr_free(&s, &sz, &cap);
	}
}

#define CHECK_INVALID(fn, number)                                                    \
	do {                                                                          \
		char *s = NULL;                                                        \
		size_t sz = 0, cap = 0;                                                  \
		assert(fn(&s, &sz, &cap, number, 0) == JSTR_RET_ERR);                     \
		assert(fn(&s, &sz, &cap, number, 1) == JSTR_RET_ERR);                     \
		assert(fn(&s, &sz, &cap, number, 37) == JSTR_RET_ERR);                    \
		assert(s == NULL && sz == 0 && cap == 0);                                 \
	} while (0)

#define CHECK_INVALID_SEP(fn, number)                                                \
	do {                                                                          \
		char *s = NULL;                                                        \
		size_t sz = 0, cap = 0;                                                  \
		assert(fn(&s, &sz, &cap, number, 0, ',') == JSTR_RET_ERR);                \
		assert(fn(&s, &sz, &cap, number, 1, ',') == JSTR_RET_ERR);                \
		assert(fn(&s, &sz, &cap, number, 37, ',') == JSTR_RET_ERR);               \
		assert(s == NULL && sz == 0 && cap == 0);                                 \
	} while (0)

int
main(void)
{
	check_unsigned();
	check_signed();

	CHECK_INVALID(jstr_utoa, 1u);
	CHECK_INVALID(jstr_ultoa, 1ul);
	CHECK_INVALID(jstr_ulltoa, 1ull);
	CHECK_INVALID(jstr_itoa, -1);
	CHECK_INVALID(jstr_ltoa, -1l);
	CHECK_INVALID(jstr_lltoa, -1ll);

	CHECK_INVALID_SEP(jstr_utoa_thousep, 1u);
	CHECK_INVALID_SEP(jstr_ultoa_thousep, 1ul);
	CHECK_INVALID_SEP(jstr_ulltoa_thousep, 1ull);
	CHECK_INVALID_SEP(jstr_itoa_thousep, -1);
	CHECK_INVALID_SEP(jstr_ltoa_thousep, -1l);
	CHECK_INVALID_SEP(jstr_lltoa_thousep, -1ll);

	return 0;
}
