/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	static const char a[] = "a\0b";
	static const char b[] = "a\0c";

	assert(jstr_cmpeq("abc", 3, "abc", 3) == 0);
	assert(jstr_cmpeq("abc", 3, "abd", 3) != 0);
	assert(jstr_cmpeq("abc", 3, "ab", 2) == 1);
	assert(jstr_cmpeq("ab", 2, "abc", 3) == 1);
	assert(jstr_cmpeq("", 0, "", 0) == 0);
	assert(jstr_cmpeq("x", 0, "y", 0) == 0);
	assert(jstr_cmpeq(a, 3, a, 3) == 0);
	assert(jstr_cmpeq(a, 3, b, 3) != 0);
	assert(jstr_cmpeq(a, 2, b, 2) == 0);
	return EXIT_SUCCESS;
}
