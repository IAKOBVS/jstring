/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	static const char hs[] = {'a', '\0', 'b', 'c'};
	static const char ne[] = {'\0', 'b', 'c'};

	assert(jstr_ends("hello", "lo"));
	assert(jstr_ends("hello", "hello"));
	assert(jstr_ends("hello", ""));
	assert(!jstr_ends("hello", "lO"));
	assert(!jstr_ends("hello", "hello!"));
	assert(!jstr_ends("hello", "ell"));
	assert(!jstr_ends("", "x"));
	assert(jstr_ends("", ""));
	assert(jstr_ends_len(hs, sizeof hs, ne, sizeof ne));
	assert(!jstr_ends_len(hs, 2, ne, sizeof ne));
	assert(jstr_ends_len(hs, sizeof hs, "", 0));
	return EXIT_SUCCESS;
}
