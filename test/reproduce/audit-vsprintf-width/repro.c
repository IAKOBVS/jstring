/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* The fallback printf length estimator only counts a field width when a
 * padding flag, precision or '*' was seen. A plain "%100d" therefore
 * estimates far less than 100 bytes, jstr_asprintf() reserves too little,
 * and vsprintf() overflows the heap buffer. */

#define _XOPEN_SOURCE 700
/* Force the fallback estimator (vsnprintf(NULL, 0, ...) is skipped). */
#define JSTR_TEST 1
#define JSTR_IMPLEMENTATION 1

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	char *s = NULL;
	size_t sz = 0;
	size_t cap = 0;
	jstr_ret_ty r = jstr_asprintf(&s, &sz, &cap, "[%100d]", 1);
	printf("ret=%d sz=%zu cap=%zu\n", (int)r, sz, cap);
	if (s) {
		printf("len=%zu\n", strlen(s));
		free(s);
	}
	return 0;
}
