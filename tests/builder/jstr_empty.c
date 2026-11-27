/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../test.h"

int
main(void)
{
	char buf[16] = "hello";
	size_t sz = 5;

	jstr_empty(buf, &sz);
	assert(sz == 0);
	assert(buf[0] == '\0');

	buf[0] = 'x';
	sz = 3;
	jstr_empty(buf, &sz);
	assert(sz == 0);
	assert(buf[0] == '\0');

	sz = 99;
	jstr_empty(NULL, &sz);
	assert(sz == 0);

	sz = 0;
	buf[0] = 'a';
	jstr_empty(buf, &sz);
	assert(sz == 0);
	assert(buf[0] == '\0');

	{
		char big[1024];
		memset(big, 0x5a, sizeof big);
		sz = sizeof big;
		jstr_empty(big, &sz);
		assert(sz == 0);
		assert(big[0] == '\0');
		assert((unsigned char)big[1] == 0x5a);
		assert((unsigned char)big[sizeof big - 1] == 0x5a);
		jstr_empty(big, &sz);
		assert(sz == 0);
		assert(big[0] == '\0');
	}

	{
		size_t cap = 1234;
		sz = 7;
		jstr_empty(NULL, &sz);
		assert(sz == 0);
		assert(cap == 1234);
	}

	return EXIT_SUCCESS;
}
