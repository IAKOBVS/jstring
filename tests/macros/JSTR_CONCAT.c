/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "jstr.h"

#define JSTR_TEST_PASTE_BAZ baz

int
main(void)
{
	int JSTR_CONCAT(foo, bar) = 7;
	assert(foobar == 7);
	int JSTR_CONCAT(foo, JSTR_TEST_PASTE_BAZ) = 9;
	assert(foobaz == 9);
	int JSTR_CONCAT(JSTR_CONCAT(a, b), c) = 11;
	assert(abc == 11);
	const char *JSTR_CONCAT(JSTR_TEST_PASTE_BAZ, _str) = "ok";
	assert(strcmp(baz_str, "ok") == 0);
	return 0;
}
