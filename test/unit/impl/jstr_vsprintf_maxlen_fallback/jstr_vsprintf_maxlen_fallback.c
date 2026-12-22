/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "jstr.h"

/* The conservative estimator in builder.h is compiled when JSTR_TEST is
 * defined (the coverage "jstrtest" variant). These conversions are supported
 * by that fallback, so its estimate must never be smaller than the real
 * vsnprintf output plus the NUL terminator. The same assertion also holds for
 * the exact vsnprintf-based implementation used by the default suite. */
static void
check_estimate_at_least_vsnprintf(const char *fmt, ...)
{
	va_list ap, copy;
	int est, need;

	va_start(ap, fmt);
	va_copy(copy, ap);
	est = jstr_vsprintf_maxlen(ap, fmt);
	va_end(ap);
	need = vsnprintf(NULL, 0, fmt, copy);
	va_end(copy);

	if (need < 0 || est < 0 || est < need + 1) {
		fprintf(stderr, "fmt=%s est=%d need=%d\n", fmt, est, need);
		abort();
	}
}

int
main(void)
{
	const char *str = "hello";
	int value = 42;
	unsigned int hex = 0xbeefu;
	unsigned int oct = 0777u;
	char ch = 'A';
	int anchor = 0;
	long lanchor = 0;
	long lvalue = -123456789L;
	unsigned long ulvalue = 123456789UL;
	long long llvalue = -1234567890123LL;
	size_t zvalue = 42;
	ptrdiff_t tvalue = -42;
	intmax_t jvalue = -42;
	wchar_t wstr[] = L"hello";

	check_estimate_at_least_vsnprintf("%s", str);
	check_estimate_at_least_vsnprintf("pre-%s-post", str);
	check_estimate_at_least_vsnprintf("%c", ch);
	check_estimate_at_least_vsnprintf("%d", value);
	check_estimate_at_least_vsnprintf("n=%d", value);
	check_estimate_at_least_vsnprintf("%x", hex);
	check_estimate_at_least_vsnprintf("%o", oct);
	check_estimate_at_least_vsnprintf("%p", (void *)&anchor);
	check_estimate_at_least_vsnprintf("%%");
	check_estimate_at_least_vsnprintf("100%%");
	/* A plain field width must be counted even without a padding flag. */
	check_estimate_at_least_vsnprintf("%100d", value);
	check_estimate_at_least_vsnprintf("%100s", str);
	check_estimate_at_least_vsnprintf("%-100d", value);
	check_estimate_at_least_vsnprintf("%0100x", hex);
	check_estimate_at_least_vsnprintf("%100.5f", 1.0);
	/* A negative '*' width means left-justified in |width| columns. */
	check_estimate_at_least_vsnprintf("%*d", -100, value);
	check_estimate_at_least_vsnprintf("%.*f", 100, 1.0);
	/* Valid conversions the fallback must accept. */
	check_estimate_at_least_vsnprintf("%ld", lvalue);
	check_estimate_at_least_vsnprintf("%lu", ulvalue);
	check_estimate_at_least_vsnprintf("%lld", llvalue);
	check_estimate_at_least_vsnprintf("%zu", zvalue);
	check_estimate_at_least_vsnprintf("%zd", zvalue);
	check_estimate_at_least_vsnprintf("%td", tvalue);
	check_estimate_at_least_vsnprintf("%jd", jvalue);
	check_estimate_at_least_vsnprintf("%lc", (wint_t)L'A');
	check_estimate_at_least_vsnprintf("%ls", wstr);
	check_estimate_at_least_vsnprintf("%hhd %hd", value, value);
	/* Each conversion must consume exactly one argument of its own type,
	 * so a later conversion still reads the right value. */
	check_estimate_at_least_vsnprintf("%d %s", value, str);
	check_estimate_at_least_vsnprintf("%f %s", 1.5, str);
	check_estimate_at_least_vsnprintf("%Lf %s", (long double)1.5, str);
	check_estimate_at_least_vsnprintf("%n %s", &anchor, str);
	check_estimate_at_least_vsnprintf("%ln %s", &lanchor, str);
	check_estimate_at_least_vsnprintf("%s %f %d", str, 1.5, value);

	return 0;
}
