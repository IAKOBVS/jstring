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
	char buf[32] = "abcdefXX";
	size_t sz = 8;
	size_t cap = sizeof(buf);
	jstr_internal_inplace_it_ty it;

	jstr_internal_inplace_init(&it, buf, &sz, &cap, 0, 8, JSTR_INPLACE_ZERO_NOOP);
	jstr_internal_inplace_stage(&it, buf + 2, 2);
	jstr_internal_inplace_commit(&it, "Z", 1);
	it.changed = 3;
	assert(jstr_internal_inplace_finalize(&it) == 3);
	assert(strcmp(buf, "abZefXX") == 0);
	assert(sz == 7);
	assert(it.dst == buf + 3);
	assert(it.src == buf + 4);

	{
		char empty[16] = "abc";
		size_t esz = 3;
		size_t ecap = sizeof(empty);
		jstr_internal_inplace_init(&it, empty, &esz, &ecap, 0, 3, JSTR_INPLACE_ZERO_NOOP);
		it.src = empty + 3;
		it.src_e = it.src;
		it.dst = empty + 3;
		it.end = empty + 3;
		it.changed = 0;
		assert(jstr_internal_inplace_finalize(&it) == 0);
		assert(strcmp(empty, "abc") == 0);
		assert(esz == 3);
	}

	{
		char same[16] = "xyz";
		size_t ssz = 3;
		size_t scap = sizeof(same);
		jstr_internal_inplace_init(&it, same, &ssz, &scap, 0, 3, JSTR_INPLACE_ZERO_NOOP);
		it.changed = 1;
		assert(jstr_internal_inplace_finalize(&it) == 1);
		assert(strcmp(same, "xyz") == 0);
		assert(ssz == 3);
	}

	return EXIT_SUCCESS;
}
