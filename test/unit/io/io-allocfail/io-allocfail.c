/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Reserve failure of jstr_io_readsystem, forced through the test-only
 * allocation-failure harness (scripts/coverage with JSTR_ALLOCFAIL=1).
 * The buffer stays untouched and the pipe is closed. The test skips itself
 * when the harness is not built in. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdlib.h>

#include "jstr.h"
#include "io.h"
#include "allocfail.h"

int
main(void)
{
	if (!jstr_test_allocfail_enabled())
		return EXIT_SUCCESS;

#if JSTR_HAVE_POPEN
	char *s = NULL;
	size_t sz = 0, cap = 0;

	jstr_test_alloc_fail_after(0);
	assert(jstr_io_readsystem(&s, &sz, &cap, "printf abc") == JSTR_RET_ERR);
	assert(s == NULL && sz == 0 && cap == 0);
	jstr_test_alloc_reset();
#endif

	return EXIT_SUCCESS;
}
