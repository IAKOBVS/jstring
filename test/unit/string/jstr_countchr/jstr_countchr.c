/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int
main(void)
{
	assert(jstr_countchr("abacaba", 'a') == 4);
	assert(jstr_countchr("", 'a') == 0);
	assert(jstr_countchr("zzz", 'z') == 3);

	/* The NUL terminator is not an occurrence: both the scalar branch and
	 * the SIMD block loop must return 0 for c == '\0'. */
	assert(jstr_countchr("abc", '\0') == 0);
	assert(jstr_countchr("", '\0') == 0);

	/* Terminator on a 64-aligned offset so the SIMD block loop (not just
	 * its prologue) processes the block holding the terminator. */
	char *const raw = malloc(192);
	assert(raw);
	char *const s = raw + ((64 - (uintptr_t)raw % 64) % 64);
	memset(s, 'a', 128);
	s[64] = '\0';
	assert(jstr_countchr(s, '\0') == 0);
	assert(jstr_countchr(s, 'a') == 64);
	/* Terminator in the middle of a block: the block's matches before it
	 * are recovered by the scalar tail. */
	s[40] = '\0';
	assert(jstr_countchr(s, 'a') == 40);
	free(raw);
	return 0;
}
