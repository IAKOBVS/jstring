/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "test.h"
#include "internal/inplace.h"

int
main(void)
{
	jstr_internal_inplace_it_ty it;
	size_t find_len;

	/* Finite budget: commit_consumed reports whether budget remains. */
	{
		char buf[16] = "abcdef";
		size_t sz = 6;

		jstr_internal_inplace_init(&it, buf, &sz, 0, 2, JSTR_INPLACE_ZERO_NOOP);
		assert(jstr_internal_inplace_scan_memchr(&it, 'c', &find_len));
		assert(it.src_e == buf + 2);
		assert(find_len == 1);
		jstr_internal_inplace_stage(&it, it.src_e, find_len);
		assert(jstr_internal_inplace_commit_consumed(&it, NULL, 0, 1) != 0);
		assert(it.n == 1);
		assert(it.changed == 1);
		assert(it.src == buf + 3);

		assert(jstr_internal_inplace_scan_memchr(&it, 'e', &find_len));
		jstr_internal_inplace_stage(&it, it.src_e, find_len);
		assert(jstr_internal_inplace_commit_consumed(&it, NULL, 0, 1) == 0);
		assert(it.n == 0);
		assert(it.changed == 2);

		assert(!jstr_internal_inplace_scan_memchr(&it, 'z', &find_len));
	}

	/* SIZE_MAX budget is never exhausted. */
	{
		char buf[16] = "abcdef";
		size_t sz = 6;

		jstr_internal_inplace_init(&it, buf, &sz, 0, (size_t)-1, JSTR_INPLACE_ZERO_NOOP);
		assert(jstr_internal_inplace_scan_strchrnul(&it, 'd', &find_len));
		assert(it.src_e == buf + 3);
		jstr_internal_inplace_stage(&it, it.src_e, find_len);
		assert(jstr_internal_inplace_commit_consumed(&it, NULL, 0, 1) != 0);
		assert(it.n == (size_t)-1);
		assert(!jstr_internal_inplace_scan_strchrnul(&it, 'z', &find_len));
	}

	/* Manual commit variant. */
	{
		char buf[16] = "abcdef";
		size_t sz = 6;

		jstr_internal_inplace_init(&it, buf, &sz, 0, 1, JSTR_INPLACE_ZERO_NOOP);
		assert(jstr_internal_inplace_scan_memchr(&it, 'b', &find_len));
		jstr_internal_inplace_stage(&it, it.src_e, find_len);
		buf[1] = 'X';
		assert(jstr_internal_inplace_commit_manual_consumed(&it, 1, 1) == 0);
		assert(it.n == 0);
		assert(it.dst == buf + 2);
		assert(it.src == buf + 2);
	}

	return EXIT_SUCCESS;
}
