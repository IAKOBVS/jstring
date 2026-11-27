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
	char buf[16] = "abcdef";
	size_t sz = 6;
	size_t cap = sizeof(buf);
	jstr_internal_inplace_it_ty it;

	jstr_internal_inplace_init(&it, buf, &sz, &cap, 2, 7, JSTR_INPLACE_ZERO_ADVANCE);
	assert(it.base == buf);
	assert(it.dst_base == buf);
	assert(it.dst == buf + 2);
	assert(it.src == buf + 2);
	assert(it.src_e == buf + 2);
	assert(it.end == buf + 6);
	assert(it.sz == &sz);
	assert(it.cap == &cap);
	assert(it.n == 7);
	assert(it.changed == 0);
	assert(it.find_len == 0);
	assert(it.prefix_len == 0);
	assert(it.prev_zero == 1);
	assert(it.matched_at_end == 0);
	assert(it.zero == JSTR_INPLACE_ZERO_ADVANCE);
	assert(strcmp(buf, "abcdef") == 0);

	jstr_internal_inplace_init(&it, buf, &sz, &cap, sz, 0, JSTR_INPLACE_ZERO_NOOP);
	assert(it.dst == buf + 6);
	assert(it.src == buf + 6);
	assert(it.end == buf + 6);
	assert(it.n == 0);
	assert(it.zero == JSTR_INPLACE_ZERO_NOOP);
	assert(it.prev_zero == 1);

	return EXIT_SUCCESS;
}
