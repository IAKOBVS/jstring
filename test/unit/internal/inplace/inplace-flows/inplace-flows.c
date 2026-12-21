/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Exercises representative valid flows of the in-place iterator so the
 * invariant assertions in internal/inplace.h are checked when enabled. */

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "test.h"
#include "internal/inplace.h"

int
main(void)
{
	char buf[64] = "abcabcabc";
	size_t sz = 9;
	jstr_internal_inplace_it_ty it;

	/* Compaction: remove every 'b', then finalize. */
	jstr_internal_inplace_init(&it, buf, &sz, 0, (size_t)-1, JSTR_INPLACE_ZERO_NOOP);
	for (;;) {
		const char *p = (const char *)memchr(it.src_e, 'b', (size_t)JSTR_DIFF(it.end, it.src_e));
		if (p == NULL)
			break;
		jstr_internal_inplace_stage(&it, p, 1);
		jstr_internal_inplace_commit(&it, NULL, 0);
		jstr_internal_inplace_consumed(&it, 1);
	}
	assert(jstr_internal_inplace_finalize(&it) == 3);
	assert(sz == 6);
	assert(strcmp(buf, "acacac") == 0);

	/* Manual commit: the caller writes the replacement. */
	{
		char man[32] = "hello world";
		size_t msz = 11;
		jstr_internal_inplace_init(&it, man, &msz, 0, 1, JSTR_INPLACE_ZERO_NOOP);
		jstr_internal_inplace_stage(&it, man + 6, 5);
		memcpy(it.dst + it.prefix_len, "there", 5);
		jstr_internal_inplace_commit_manual(&it, 5);
		jstr_internal_inplace_consumed(&it, 1);
		assert(jstr_internal_inplace_finalize(&it) == 1);
		assert(strcmp(man, "hello there") == 0);
	}

	/* Rebuild commit: a zero-length match under ZERO_ADVANCE still advances. */
	{
		char z[16] = "abc";
		size_t zsz = 3;
		jstr_internal_inplace_init(&it, z, &zsz, 0, 3, JSTR_INPLACE_ZERO_ADVANCE);
		jstr_internal_inplace_stage(&it, it.src, 0);
		jstr_internal_inplace_commit_manual(&it, 0);
		jstr_internal_inplace_consumed(&it, 1);
		assert(it.prev_zero == 1);
		assert(it.src == z + 1);
	}

	/* Overlap-safe commit. */
	{
		char ov[16] = "abcdef";
		size_t osz = 6;
		jstr_internal_inplace_init(&it, ov, &osz, 0, 1, JSTR_INPLACE_ZERO_NOOP);
		jstr_internal_inplace_stage(&it, ov + 2, 2);
		jstr_internal_inplace_commit_ov(&it, ov + 4, 2);
		jstr_internal_inplace_consumed(&it, 1);
		assert(memcmp(ov, "abefef", 7) == 0);
	}

	/* Rebase after a simulated reallocation. */
	{
		char oldb[16] = "abcdef";
		char newb[16];
		size_t rsz = 6;
		memcpy(newb, oldb, sizeof(oldb));
		jstr_internal_inplace_init(&it, oldb, &rsz, 0, 1, JSTR_INPLACE_ZERO_NOOP);
		jstr_internal_inplace_stage(&it, oldb + 2, 2);
		it.base = newb;
		jstr_internal_inplace_rebase(&it, (uintptr_t)oldb);
		jstr_internal_inplace_commit(&it, "XY", 2);
		jstr_internal_inplace_consumed(&it, 1);
		assert(jstr_internal_inplace_finalize(&it) == 1);
		assert(strcmp(newb, "abXYef") == 0);
	}

	return EXIT_SUCCESS;
}
