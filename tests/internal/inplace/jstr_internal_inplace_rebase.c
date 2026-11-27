/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../../test.h"
#include "internal/inplace.h"

int
main(void)
{
	char oldbuf[16] = "abcdefgh";
	char newbuf[16] = "abcdefgh";
	size_t sz = 8;
	size_t cap = sizeof(oldbuf);
	jstr_internal_inplace_it_ty it;

	jstr_internal_inplace_init(&it, oldbuf, &sz, &cap, 2, 3, JSTR_INPLACE_ZERO_NOOP);
	it.src = oldbuf + 4;
	it.src_e = oldbuf + 5;
	it.dst = oldbuf + 3;
	it.dst_base = oldbuf + 1;
	it.end = oldbuf + 8;
	it.changed = 2;
	it.base = newbuf;

	jstr_internal_inplace_rebase(&it, (uintptr_t)oldbuf);
	assert(it.src == newbuf + 4);
	assert(it.src_e == newbuf + 5);
	assert(it.dst == newbuf + 3);
	assert(it.dst_base == newbuf + 1);
	assert(it.end == newbuf + 8);
	assert(it.base == newbuf);
	assert(it.sz == &sz);
	assert(it.cap == &cap);
	assert(it.n == 3);
	assert(it.changed == 2);
	assert(it.find_len == 0);
	assert(it.prefix_len == 0);
	assert(sz == 8);
	assert(cap == sizeof(oldbuf));

	it.src = oldbuf;
	it.src_e = oldbuf;
	it.dst = oldbuf;
	it.dst_base = oldbuf;
	it.end = oldbuf;
	it.base = newbuf;
	jstr_internal_inplace_rebase(&it, (uintptr_t)oldbuf);
	assert(it.src == newbuf);
	assert(it.src_e == newbuf);
	assert(it.dst == newbuf);
	assert(it.dst_base == newbuf);
	assert(it.end == newbuf);

	return EXIT_SUCCESS;
}
