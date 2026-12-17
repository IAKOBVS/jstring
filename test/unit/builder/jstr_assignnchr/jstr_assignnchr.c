/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "test.h"

int
main(void)
{

	char *s = NULL;
	size_t sz = 0, cap = 0;

	assert(jstr_assignnchr(&s, &sz, &cap, 'x', 5) == JSTR_RET_SUCC);
	assert(sz == 5);
	assert(memcmp(s, "xxxxx", 6) == 0);

	/* shrink */
	assert(jstr_assignnchr(&s, &sz, &cap, 'y', 2) == JSTR_RET_SUCC);
	assert(sz == 2);
	assert(memcmp(s, "yy", 3) == 0);

	/* zero empties */
	assert(jstr_assignnchr(&s, &sz, &cap, 'z', 0) == JSTR_RET_SUCC);
	assert(sz == 0);
	assert(s[0] == '\0');

	/* grow from empty */
	assert(jstr_assignnchr(&s, &sz, &cap, 'w', 3) == JSTR_RET_SUCC);
	assert(sz == 3);
	assert(memcmp(s, "www", 4) == 0);

	/* n = SIZE_MAX: n + 1 wraps to 0, which used to let the reserve succeed
	 * with a tiny buffer before memset wrote SIZE_MAX bytes. It must fail
	 * with JSTR_RET_ERR and leave the buffer, size and capacity untouched. */
	{
		char *old_s = s;
		size_t old_sz = sz, old_cap = cap;
		assert(jstr_assignnchr(&s, &sz, &cap, 'v', SIZE_MAX) == JSTR_RET_ERR);
		assert(s == old_s);
		assert(sz == old_sz);
		assert(cap == old_cap);
	}

	jstr_free(&s, &sz, &cap);
	return EXIT_SUCCESS;
}
