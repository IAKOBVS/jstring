/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Direct test for the in-place regex scan guard. The helper is static inline
 * inside the implementation-only section of include/regex.h. */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"
#include "regex.h"
#include "internal/inplace.h"

int
main(void)
{
	char buf[16] = "abcdef";
	size_t sz = 6;
	jstr_internal_inplace_it_ty it;
	int matched = -1;

	jstr_internal_inplace_init(&it, buf, &sz, 0, 6, JSTR_INPLACE_ZERO_NOOP);
	it.end = buf + 6;

	it.src_e = buf + 2;
	assert(jstr_internal_re_inplace_scan_guard(&it, &matched) == 0);
	assert(matched == 0);

	/* No previous match ended at the window end yet: allow one. */
	it.src_e = it.end;
	assert(jstr_internal_re_inplace_scan_guard(&it, &matched) == 0);
	assert(matched == 1);

	/* The previous empty match was at end - 1 and advanced here. */
	it.prev_end = 5;
	assert(jstr_internal_re_inplace_scan_guard(&it, &matched) == 0);
	assert(matched == 1);

	/* The previous match already ended at the window end: stop. */
	it.prev_end = 6;
	assert(jstr_internal_re_inplace_scan_guard(&it, &matched) == 1);
	assert(matched == 1);

	it.src_e = it.end + 1;
	assert(jstr_internal_re_inplace_scan_guard(&it, &matched) == 1);
	assert(matched == 0);

	it.end = buf;
	it.src_e = buf;
	it.prev_end = 0;
	assert(jstr_internal_re_inplace_scan_guard(&it, &matched) == 1);
	assert(matched == 1);

	return EXIT_SUCCESS;
}
