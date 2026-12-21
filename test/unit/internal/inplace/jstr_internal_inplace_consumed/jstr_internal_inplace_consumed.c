/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "test.h"
#include "internal/inplace.h"

int
main(void)
{
	char buf[32] = "abcdefghi";
	size_t sz = 9;
	jstr_internal_inplace_it_ty it;

	jstr_internal_inplace_init(&it, buf, &sz, 0, 3, JSTR_INPLACE_ZERO_ADVANCE);
	jstr_internal_inplace_stage(&it, buf + 3, 2);
	jstr_internal_inplace_commit(&it, "XY", 2);
	jstr_internal_inplace_consumed(&it, 1);
	assert(it.n == 2);
	assert(it.changed == 1);
	assert(it.prev_zero == 0);

	jstr_internal_inplace_stage(&it, it.src, 0);
	jstr_internal_inplace_commit(&it, NULL, 0);
	jstr_internal_inplace_consumed(&it, 0);
	assert(it.n == 1);
	assert(it.changed == 1);
	assert(it.prev_zero == 1);

	jstr_internal_inplace_stage(&it, it.src, 1);
	jstr_internal_inplace_commit_ov(&it, "Z", 1);
	jstr_internal_inplace_consumed(&it, 0);
	assert(it.n == 0);
	assert(it.changed == 1);
	assert(it.prev_zero == 0);

	/* n == 0 is not decremented below zero. */
	jstr_internal_inplace_consumed(&it, 1);
	assert(it.n == 0);
	assert(it.changed == 2);

	/* SIZE_MAX budget is never exhausted. */
	{
		char all[8] = "abc";
		size_t asz = 3;
		jstr_internal_inplace_init(&it, all, &asz, 0, (size_t)-1, JSTR_INPLACE_ZERO_NOOP);
		jstr_internal_inplace_stage(&it, all + 1, 1);
		jstr_internal_inplace_commit(&it, NULL, 0);
		jstr_internal_inplace_consumed(&it, 1);
		assert(it.n == (size_t)-1);
		assert(it.changed == 1);
	}

	/* Manual commits keep working with consumed. */
	{
		char rebuild_buf[16] = "abcdefghi";
		size_t rebuild_sz = 9;
		jstr_internal_inplace_init(&it, rebuild_buf, &rebuild_sz, 0, 1, JSTR_INPLACE_ZERO_NOOP);
		jstr_internal_inplace_stage(&it, rebuild_buf + 1, 1);
		jstr_internal_inplace_commit_manual(&it, 2);
		jstr_internal_inplace_consumed(&it, 1);
		assert(it.changed == 1);
		assert(it.n == 0);
	}

	return EXIT_SUCCESS;
}
