/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Branch edges in the replace helpers:
 *  - jstr_insert_len() size-overflow guard for *sz + src_len + 1,
 *  - jstr_rmspn_from() when every byte is accepted (no reject byte),
 *  - jstr_rmnchr_len_from()/jstr_rmnchr_from() with n == 0. */

#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	/* *sz + src_len does not overflow but *sz + src_len + 1 does. */
	{
		char buf[8] = "x";
		char *s = buf;
		size_t sz = SIZE_MAX - 1, cap = SIZE_MAX;
		assert(jstr_insert_len(&s, &sz, &cap, 0, "y", 1) == JSTR_RET_ERR);
		assert(s == buf);
		assert(sz == SIZE_MAX - 1);
	}

	/* No reject byte: the span runs to the NUL and nothing is removed. */
	{
		char buf[] = "abc";
		size_t sz = 3;
		assert(jstr_rmspn_from(buf, &sz, 0, "xyz") == 0);
		assert(sz == 3);
		assert(strcmp(buf, "abc") == 0);
	}

	/* n == 0 removes nothing. */
	{
		char buf[] = "abc";
		size_t sz = 3;
		assert(jstr_rmnchr_len_from(buf, &sz, 0, 'a', 0) == 0);
		assert(sz == 3);
		assert(strcmp(buf, "abc") == 0);
	}
	{
		char buf[] = "abc";
		size_t sz = 3;
		assert(jstr_rmnchr_from(buf, &sz, 0, 'a', 0) == 0);
		assert(sz == 3);
		assert(strcmp(buf, "abc") == 0);
	}

	return 0;
}
