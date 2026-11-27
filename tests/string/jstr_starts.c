/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	static const char hs[] = {'a', '\0', 'b', 'c'};
	static const char ne[] = {'a', '\0', 'b'};

	assert(jstr_starts("hello", "he"));
	assert(jstr_starts("hello", "hello"));
	assert(jstr_starts("hello", ""));
	assert(!jstr_starts("hello", "He"));
	assert(!jstr_starts("hello", "hello!"));
	assert(!jstr_starts("hello", "ell"));
	assert(!jstr_starts("", "x"));
	assert(jstr_starts("", ""));
	assert(jstr_starts_len(hs, sizeof hs, ne, sizeof ne));
	assert(!jstr_starts_len(hs, 1, ne, sizeof ne));
	assert(jstr_starts_len(hs, sizeof hs, "", 0));
	return EXIT_SUCCESS;
}
