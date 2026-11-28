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
	char buf[32] = "abcdefghi";
	size_t sz = 9;
	size_t cap = sizeof(buf);
	jstr_internal_inplace_it_ty it;

	jstr_internal_inplace_init(&it, buf, &sz, &cap, 0, 3, JSTR_INPLACE_ZERO_ADVANCE);
	assert(it.phase == JSTR_INPLACE_PHASE_SCAN);
	jstr_internal_inplace_stage(&it, buf + 3, 2);
	assert(it.phase == JSTR_INPLACE_PHASE_STAGED);
	jstr_internal_inplace_commit(&it, "XY", 2);
	assert(it.phase == JSTR_INPLACE_PHASE_SCAN);
	jstr_internal_inplace_consumed(&it, 1);
	assert(it.phase == JSTR_INPLACE_PHASE_SCAN);
	assert(it.n == 2);
	assert(it.changed == 1);
	assert(it.prev_zero == 0);

	jstr_internal_inplace_stage(&it, it.src, 0);
	jstr_internal_inplace_commit(&it, NULL, 0);
	jstr_internal_inplace_consumed(&it, 0);
	assert(it.n == 1);
	assert(it.changed == 1);
	assert(it.prev_zero == 1);

	jstr_internal_inplace_mark_grow(&it);
	assert(it.phase == JSTR_INPLACE_PHASE_GROW);
	jstr_internal_inplace_rebase(&it, (uintptr_t)buf);
	assert(it.phase == JSTR_INPLACE_PHASE_REBASE);
	jstr_internal_inplace_mark_rebuild(&it);
	assert(it.phase == JSTR_INPLACE_PHASE_REBUILD);
	jstr_internal_inplace_stage(&it, it.src, 1);
	jstr_internal_inplace_commit_ov(&it, "Z", 1);
	assert(it.phase == JSTR_INPLACE_PHASE_REBUILD);
	jstr_internal_inplace_consumed(&it, 0);
	assert(it.phase == JSTR_INPLACE_PHASE_REBUILD);
	assert(it.n == 0);
	assert(it.changed == 1);

	jstr_internal_inplace_mark_error(&it);
	assert(it.phase == JSTR_INPLACE_PHASE_ERR);
	jstr_internal_inplace_mark_done(&it);
	assert(it.phase == JSTR_INPLACE_PHASE_DONE);
	assert(jstr_internal_inplace_finalize(&it) == 1);
	assert(it.phase == JSTR_INPLACE_PHASE_DONE);

	{
		char all[8] = "abc";
		size_t asz = 3;
		size_t acap = sizeof(all);
		jstr_internal_inplace_init(&it, all, &asz, &acap, 0, (size_t)-1, JSTR_INPLACE_ZERO_NOOP);
		jstr_internal_inplace_stage(&it, all + 1, 1);
		jstr_internal_inplace_commit(&it, NULL, 0);
		jstr_internal_inplace_consumed(&it, 1);
		assert(it.n == (size_t)-1);
		assert(it.changed == 1);
		assert(it.phase == JSTR_INPLACE_PHASE_SCAN);
	}

	{
		char rebuild_buf[16] = "abcdefghi";
		size_t rebuild_sz = 9;
		size_t rebuild_cap = sizeof(rebuild_buf);
		jstr_internal_inplace_init(&it, rebuild_buf, &rebuild_sz, &rebuild_cap, 0, 1, JSTR_INPLACE_ZERO_NOOP);
		jstr_internal_inplace_mark_rebuild(&it);
		jstr_internal_inplace_stage(&it, rebuild_buf + 1, 1);
		jstr_internal_inplace_commit_manual_rebuild(&it, 2);
		jstr_internal_inplace_consumed(&it, 1);
		assert(it.phase == JSTR_INPLACE_PHASE_REBUILD);
	}

	return EXIT_SUCCESS;
}
