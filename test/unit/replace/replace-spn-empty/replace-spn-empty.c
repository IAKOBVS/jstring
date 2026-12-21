/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* jstr_rmspn_from() short-circuit edges: an empty buffer at start_idx and an
 * empty reject set both leave the string unchanged. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"
#include "replace.h"

int
main(void)
{
	char empty[2] = { '\0', '\0' };
	size_t sz = 1;
	assert(jstr_rmspn_from(empty, &sz, 0, "x") == 0);
	assert(sz == 0);

	char buf[] = "abc";
	sz = 3;
	assert(jstr_rmspn_from(buf, &sz, 0, "") == 0);
	assert(sz == 3);
	assert(strcmp(buf, "abc") == 0);

	assert(jstr_rmspn_from(buf, &sz, 3, "x") == 0);
	assert(sz == 3);
	return EXIT_SUCCESS;
}
