/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../test.h"

int
main(void)
{
	const char s[] = "abcabc";

	assert(jstr_strchrnul(s, 'b') == s + 1);
	assert(jstr_strchrnul(s, 'c') == s + 2);
	assert(jstr_strchrnul(s, 'z') == s + strlen(s));
	assert(jstr_strchrnul(s, '\0') == s + strlen(s));
	{
		const char empty[] = "";
		assert(jstr_strchrnul(empty, 'a') == empty);
		assert(jstr_strchrnul(empty, '\0') == empty);
	}
	assert(*jstr_strchrnul(s, 'z') == '\0');
	return EXIT_SUCCESS;
}
