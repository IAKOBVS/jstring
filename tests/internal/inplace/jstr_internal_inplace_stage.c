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
	char buf[16] = "abcdefgh";
	size_t sz = 8;
	size_t cap = sizeof(buf);
	jstr_internal_inplace_it_ty it;

	jstr_internal_inplace_init(&it, buf, &sz, &cap, 2, 0, JSTR_INPLACE_ZERO_NOOP);
	jstr_internal_inplace_stage(&it, buf + 5, 2);
	assert(it.find_len == 2);
	assert(it.prefix_len == 3);
	assert(it.src == buf + 2);
	assert(it.dst == buf + 2);
	assert(it.src_e == buf + 2);
	assert(it.end == buf + 8);

	jstr_internal_inplace_stage(&it, buf + 2, 0);
	assert(it.find_len == 0);
	assert(it.prefix_len == 0);

	jstr_internal_inplace_stage(&it, it.end, 0);
	assert(it.find_len == 0);
	assert(it.prefix_len == JSTR_PTR_DIFF(it.end, it.src));
	assert(strcmp(buf, "abcdefgh") == 0);

	return EXIT_SUCCESS;
}
