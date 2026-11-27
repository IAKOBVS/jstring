/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../../test.h"
#include "internal/inplace.h"

int
main(void)
{
	char buf[32] = "abcdefghi";
	size_t sz = 9;
	size_t cap = sizeof(buf);
	jstr_internal_inplace_it_ty it;

	jstr_internal_inplace_init(&it, buf, &sz, &cap, 0, 9, JSTR_INPLACE_ZERO_NOOP);
	jstr_internal_inplace_stage(&it, buf + 3, 2);
	buf[3] = 'Z';
	jstr_internal_inplace_commit_manual(&it, 1);
	assert(memcmp(buf, "abcZefghi", 10) == 0);
	assert(it.dst == buf + 4);
	assert(it.src == buf + 5);
	assert(it.src_e == it.src);
	assert(it.matched_at_end == 0);

	jstr_internal_inplace_stage(&it, it.src + 1, 1);
	buf[5] = 'Y';
	jstr_internal_inplace_commit_manual(&it, 1);
	assert(memcmp(buf, "abcZYYghi", 10) == 0);
	assert(it.dst == buf + 6);
	assert(it.src == buf + 7);

	{
		char zero[16] = "abc";
		size_t zsz = 3;
		size_t zcap = sizeof(zero);
		jstr_internal_inplace_init(&it, zero, &zsz, &zcap, 0, 3, JSTR_INPLACE_ZERO_ADVANCE);
		jstr_internal_inplace_stage(&it, zero + 1, 0);
		jstr_internal_inplace_commit_manual(&it, 0);
		assert(it.dst == zero + 2);
		assert(it.src == zero + 2);
		assert(memcmp(zero, "abc", 4) == 0);

		jstr_internal_inplace_stage(&it, it.src, 0);
		jstr_internal_inplace_commit_manual(&it, 0);
		assert(it.dst == zero + 3);
		assert(it.src == zero + 3);
		assert(it.matched_at_end == 1);
	}

	{
		char move[16] = "abcdef";
		size_t msz = 6;
		size_t mcap = sizeof(move);
		jstr_internal_inplace_init(&it, move, &msz, &mcap, 1, 6, JSTR_INPLACE_ZERO_NOOP);
		it.dst = move + 3;
		it.src = move + 1;
		jstr_internal_inplace_stage(&it, move + 2, 2);
		jstr_internal_inplace_commit_manual(&it, 0);
		assert(memcmp(move, "abcbef", 7) == 0);
		assert(it.dst == move + 4);
		assert(it.src == move + 4);
	}

	return EXIT_SUCCESS;
}
