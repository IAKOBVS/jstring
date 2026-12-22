/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Branch edges of the NUL-terminated prefix/search helpers:
 *  - jstr_strstrnul() with an empty needle,
 *  - jstr_startscase() when the first bytes differ (non-empty and empty
 *    needle),
 *  - jstr_startscase_len() with a needle longer than the haystack,
 *  - jstr_startscasenul() when the first bytes match but the rest does not. */

#include <assert.h>
#include <stddef.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	const char hs[] = "hello world";

	{
		const char *p = jstr_strstrnul(hs, "");
		assert(p == hs);
		assert(*p == 'h');
		assert(jstr_strstrnul_len(hs, sizeof hs - 1, "", 0) == hs);
		assert(strstr(hs, "") == hs);
	}

	assert(jstr_startscase("abc", "ABC") == 1);
	assert(jstr_startscase("abc", "abd") == 0);
	assert(jstr_startscase("abc", "") == 1);
	assert(jstr_startscase("", "a") == 0);

	assert(jstr_startscase_len("abcdef", 6, "ABC", 3) == 1);
	assert(jstr_startscase_len("abcdef", 6, "ABCX", 4) == 0);
	assert(jstr_startscase_len("abc", 3, "abcdef", 6) == 0);

	assert(jstr_startscasenul("Hello World", "hello") == 5);
	assert(jstr_startscasenul("Hello World", "help") == 0);
	assert(jstr_startscasenul("Hello World", "world") == 0);

	return 0;
}
