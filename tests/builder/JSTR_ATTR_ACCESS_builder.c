/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../test.h"

int
main(void)
{
	char *s = NULL;
	size_t sz = 0;
	size_t cap = 0;
	const jstr_cat_arg_ty args[] = { { "ab", 2 }, { "cd", 2 } };

	assert(jstr_cat(&s, &sz, &cap, args, 2) == JSTR_RET_SUCC);
	assert(s != NULL);
	assert(sz == 4);
	assert(cap >= 5);
	assert(memcmp(s, "abcd", 5) == 0);

	assert(jstr_cat(&s, &sz, &cap, args, 0) == JSTR_RET_SUCC);
	assert(sz == 4);
	assert(memcmp(s, "abcd", 5) == 0);

	assert(jstr_cat(&s, &sz, &cap, NULL, 0) == JSTR_RET_SUCC);
	assert(sz == 4);
	assert(memcmp(s, "abcd", 5) == 0);

	{
		const jstr_cat_arg_ty empty[] = { { NULL, 0 } };
		assert(jstr_cat(&s, &sz, &cap, empty, 1) == JSTR_RET_SUCC);
		assert(sz == 4);
		assert(memcmp(s, "abcd", 5) == 0);
	}

	{
		const char chunk[] = "ef";
		const jstr_cat_arg_ty one[] = { { chunk, sizeof(chunk) - 1 } };
		assert(jstr_cat(&s, &sz, &cap, one, 1) == JSTR_RET_SUCC);
		assert(sz == 6);
		assert(memcmp(s, "abcdef", 7) == 0);
	}

	free(s);
	return EXIT_SUCCESS;
}
