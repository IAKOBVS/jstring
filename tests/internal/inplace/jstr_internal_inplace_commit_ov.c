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
	char buf[32] = "abcdefgh";
	size_t sz = 8;
	size_t cap = sizeof(buf);
	jstr_internal_inplace_it_ty it;

	jstr_internal_inplace_init(&it, buf, &sz, &cap, 0, 8, JSTR_INPLACE_ZERO_NOOP);
	jstr_internal_inplace_stage(&it, buf + 2, 2);
	jstr_internal_inplace_commit_ov(&it, buf + 4, 2);
	assert(memcmp(buf, "abefefgh", 9) == 0);
	assert(it.dst == buf + 4);
	assert(it.src == buf + 4);
	assert(it.src_e == it.src);
	assert(it.matched_at_end == 0);

	jstr_internal_inplace_stage(&it, it.src + 1, 1);
	jstr_internal_inplace_commit_ov(&it, "Z", 1);
	assert(memcmp(buf, "abefeZgh", 9) == 0);
	assert(it.dst == buf + 6);
	assert(it.src == buf + 6);

	{
		char empty[16] = "abc";
		size_t esz = 3;
		size_t ecap = sizeof(empty);
		jstr_internal_inplace_init(&it, empty, &esz, &ecap, 0, 3, JSTR_INPLACE_ZERO_ADVANCE);
		jstr_internal_inplace_stage(&it, empty + 1, 1);
		jstr_internal_inplace_commit_ov(&it, "", 0);
		assert(it.dst == empty + 1);
		assert(it.src == empty + 2);
		assert(it.matched_at_end == 0);
		assert(memcmp(empty, "abc", 4) == 0);
	}

	{
		char move[16] = "abcdef";
		size_t msz = 6;
		size_t mcap = sizeof(move);
		jstr_internal_inplace_init(&it, move, &msz, &mcap, 1, 6, JSTR_INPLACE_ZERO_NOOP);
		it.dst = move + 3;
		it.src = move + 1;
		jstr_internal_inplace_stage(&it, move + 2, 2);
		jstr_internal_inplace_commit_ov(&it, move + 4, 2);
		assert(memcmp(move, "abcbef", 7) == 0);
		assert(it.dst == move + 6);
		assert(it.src == move + 4);
	}

	{
		char zero[16] = "abc";
		size_t zsz = 3;
		size_t zcap = sizeof(zero);
		jstr_internal_inplace_init(&it, zero, &zsz, &zcap, 0, 3, JSTR_INPLACE_ZERO_ADVANCE);
		it.dst = zero + 8;
		it.src = zero;
		it.src_e = zero + 1;
		jstr_internal_inplace_stage(&it, zero + 1, 0);
		jstr_internal_inplace_commit_ov(&it, "Z", 1);
		assert(zero[8] == 'a');
		assert(zero[9] == 'Z');
		assert(it.dst == zero + 10);
		assert(it.src == zero + 1);
		assert(it.src_e == it.src);
		assert(it.matched_at_end == 0);
	}

	return EXIT_SUCCESS;
}
