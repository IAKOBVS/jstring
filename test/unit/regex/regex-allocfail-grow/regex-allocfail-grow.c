/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Scratch-region growth reserve failure in the regex replace core, forced
 * through the test-only allocation-failure harness (scripts/coverage with
 * JSTR_ALLOCFAIL=1). The initial scratch reserve already fits in cap, so the
 * failure is the in-loop grow. On failure the buffer, size, and capacity must
 * be unchanged. The test skips itself when the harness is not built in. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"
#include "regex.h"
#include "allocfail.h"

int
main(void)
{
	if (!jstr_test_allocfail_enabled())
		return EXIT_SUCCESS;

	jstr_re_ty re = JSTR_INIT;
	assert(jstr_re_comp(&re, "a", 0) == JSTR_RE_RET_NOERROR);

	/* jstr_re_rplcn_backref_len_from_exec: initial scratch reserve fits
	 * (cap >= 2 * sz + 2); the first replacement grows past cap and that
	 * reserve fails. */
	{
		char *s = malloc(16);
		char *const s0 = s;
		size_t sz = 4, cap = 16;
		assert(s);
		strcpy(s, "aaaa");
		jstr_test_alloc_fail_after(0);
		assert(jstr_re_rplcn_backref_len_from_exec(&re, &s, &sz, &cap, 0, "0123456789", 10, 0, 1, (size_t)-1) == -(jstr_re_off_ty)JSTR_RE_RET_ESPACE);
		assert(s == s0 && sz == 4 && cap == 16 && memcmp(s, "aaaa", 5) == 0);
		jstr_test_alloc_reset();
		free(s);
	}

	jstr_re_free(&re);
	return EXIT_SUCCESS;
}
