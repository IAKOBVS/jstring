/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <stddef.h>
#include <string.h>

#include "rigor.h"

/* jstr_repeat_len_unsafe_p: for n < 2 the checked wrapper jstr_repeat_len
 * treats the call as a no-op, otherwise the input is repeated n times. */
static void
test_repeat_property(void)
{
	unsigned char src[9], got[8 * 4 + 2], want[8 * 4 + 2];

	for (int trial = 0; trial < 8; ++trial) {
		for (size_t sz = 2; sz <= 8; ++sz) {
			for (size_t n = 0; n <= 4; ++n) {
				size_t total;

				rigor_fill(src, sz, 0);
				memset(got, 0x7f, sizeof got);
				memcpy(got, src, sz + 1);
				if (n < 2) {
					memcpy(want, src, sz + 1);
					total = sz;
				} else {
					total = sz * n;
					for (size_t i = 0; i < total; ++i)
						want[i] = src[i % sz];
					want[total] = 0;
				}
				char *end = jstr_repeat_len_unsafe_p((char *)got, sz, n);
				RCHECK(end == (char *)got + total);
				RCHECK(!memcmp(got, want, total + 1));
				RCHECK(got[total + 1] == 0x7f);
			}
		}
	}
}

static void
test_zero_length_reverse(void)
{
	{
		char dst[4];
		memset(dst, 0x7f, sizeof dst);
		jstr_revcpy_len(dst, "", 0);
		RCHECK(dst[0] == '\0');
		RCHECK(dst[1] == 0x7f);
		RCHECK(dst[2] == 0x7f);
	}
	{
		char dst[4];
		memset(dst, 0x7f, sizeof dst);
		jstr_revcpy_len(dst, "abc", 0);
		RCHECK(dst[0] == '\0');
		RCHECK(dst[1] == 0x7f);
	}
	{
		char b[4];
		memset(b, 0x7f, sizeof b);
		b[0] = '\0';
		jstr_rev_len(b, 0);
		RCHECK(b[0] == '\0');
		RCHECK(b[1] == 0x7f);
		RCHECK(b[2] == 0x7f);
	}
	{
		char b[4] = "abc";
		jstr_rev_len(b, 0);
		RCHECK(!strcmp(b, "abc"));
	}
}

int
main(void)
{
	test_repeat_property();
	test_zero_length_reverse();
	return 0;
}
