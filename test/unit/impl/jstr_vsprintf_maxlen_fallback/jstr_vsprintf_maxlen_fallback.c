/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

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

	return 0;
}
