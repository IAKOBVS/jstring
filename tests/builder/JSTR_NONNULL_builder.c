/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../test.h"

int
main(void)
{
	jstr_ty j = JSTR_INIT;
	const jstr_cat_arg_ty args[] = { { "ab", 2 }, { "c", 1 } };

	assert(jstr_cat_j(&j, args, 2) == JSTR_RET_SUCC);
	assert(j.data != NULL);
	assert(j.size == 3);
	assert(j.capacity >= 4);
	assert(memcmp(j.data, "abc", 4) == 0);

	assert(jstr_cat_j(&j, args, 0) == JSTR_RET_SUCC);
	assert(j.size == 3);
	assert(memcmp(j.data, "abc", 4) == 0);

	{
		const jstr_cat_arg_ty empty[] = { { NULL, 0 } };
		assert(jstr_cat_j(&j, empty, 1) == JSTR_RET_SUCC);
		assert(j.size == 3);
		assert(memcmp(j.data, "abc", 4) == 0);
	}

	jstr_empty(j.data, &j.size);
	assert(j.size == 0);
	assert(j.data[0] == '\0');
	assert(j.capacity >= 4);

	jstr_free_j(&j);
	return EXIT_SUCCESS;
}
