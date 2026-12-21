/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Reserve failures in the asprintf family, forced deterministically through
 * the test-only allocation-failure harness (scripts/coverage with
 * JSTR_ALLOCFAIL=1). On failure the buffer, size and capacity must be left
 * untouched. The test skips itself when the harness is not built in. */

#include <assert.h>
#include <stdlib.h>

#include "jstr.h"
#include "allocfail.h"

int
main(void)
{
	if (!jstr_test_allocfail_enabled())
		return EXIT_SUCCESS;

	char *s = NULL;
	size_t sz = 0, cap = 0;

	/* jstr_asprintf: jstr_reserveexact failure. */
	jstr_test_alloc_fail_after(0);
	assert(jstr_asprintf(&s, &sz, &cap, "%100d", 1) == JSTR_RET_ERR);
	assert(s == NULL && sz == 0 && cap == 0);
	jstr_test_alloc_reset();

	/* jstr_asprintf_j: jstr_reserveexact failure. */
	{
		jstr_ty j = JSTR_INIT;
		jstr_test_alloc_fail_after(0);
		assert(jstr_asprintf_j(&j, "%100d", 1) == JSTR_RET_ERR);
		assert(j.data == NULL && j.size == 0 && j.capacity == 0);
		jstr_test_alloc_reset();
	}

	/* jstr_asprintf_append: jstr_reserve failure. */
	assert(jstr_append_len(&s, &sz, &cap, "x", 1) == JSTR_RET_SUCC);
	{
		const size_t sz0 = sz, cap0 = cap;
		jstr_test_alloc_fail_after(0);
		assert(jstr_asprintf_append(&s, &sz, &cap, "%100d", 1) == JSTR_RET_ERR);
		assert(sz == sz0 && cap == cap0);
		jstr_test_alloc_reset();
	}
	jstr_free(&s, &sz, &cap);

	/* jstr_asprintf_append_j: jstr_reserve failure. */
	{
		jstr_ty j = JSTR_INIT;
		assert(jstr_append_len(&j.data, &j.size, &j.capacity, "x", 1) == JSTR_RET_SUCC);
		const size_t sz0 = j.size, cap0 = j.capacity;
		jstr_test_alloc_fail_after(0);
		assert(jstr_asprintf_append_j(&j, "%100d", 1) == JSTR_RET_ERR);
		assert(j.size == sz0 && j.capacity == cap0);
		jstr_test_alloc_reset();
		jstr_free_j(&j);
	}

	/* jstr_asprintf_from: jstr_reserve failure. */
	assert(jstr_append_len(&s, &sz, &cap, "x", 1) == JSTR_RET_SUCC);
	{
		const size_t sz0 = sz, cap0 = cap;
		jstr_test_alloc_fail_after(0);
		assert(jstr_asprintf_from(&s, &sz, &cap, 0, "%100d", 1) == JSTR_RET_ERR);
		assert(sz == sz0 && cap == cap0);
		jstr_test_alloc_reset();
	}
	jstr_free(&s, &sz, &cap);

	/* jstr_asprintf_from_j: jstr_reserve failure. */
	{
		jstr_ty j = JSTR_INIT;
		assert(jstr_append_len(&j.data, &j.size, &j.capacity, "x", 1) == JSTR_RET_SUCC);
		const size_t sz0 = j.size, cap0 = j.capacity;
		jstr_test_alloc_fail_after(0);
		assert(jstr_asprintf_from_j(&j, 0, "%100d", 1) == JSTR_RET_ERR);
		assert(j.size == sz0 && j.capacity == cap0);
		jstr_test_alloc_reset();
		jstr_free_j(&j);
	}

	return EXIT_SUCCESS;
}
