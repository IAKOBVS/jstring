/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Scalar prologue of the SIMD tolower/toupper string conversions: the input
 * must be unaligned so the prologue runs, and a NUL inside the prologue makes
 * the early return execute. malloc() returns a suitably aligned block, so
 * starting one byte past it guarantees a non-empty prologue. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	char *buf = malloc(64);
	assert(buf);

	memset(buf, 0, 64);
	strcpy(buf + 1, "A");
	assert(jstr_tolowerstr_p(buf + 1) == buf + 2);
	assert(buf[1] == 'a');

	memset(buf, 0, 64);
	strcpy(buf + 1, "a");
	assert(jstr_toupperstr_p(buf + 1) == buf + 2);
	assert(buf[1] == 'A');

	/* A longer unaligned string still ends in the prologue when its NUL
	 * is close to the alignment boundary. */
	memset(buf, 0, 64);
	strcpy(buf + 1, "AB");
	assert(jstr_tolowerstr_p(buf + 1) == buf + 3);
	assert(memcmp(buf + 1, "ab", 3) == 0);

	free(buf);
	return EXIT_SUCCESS;
}
