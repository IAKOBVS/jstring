/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>

#include "jstr.h"

int
main(void)
{
	long x = JSTR_INTERNAL_CAST(long, 42);
	assert(x == 42);
	unsigned long y = JSTR_INTERNAL_CAST(unsigned long, 43);
	assert(y == 43ul);
	char buf[4] = { 0 };
	void *p = JSTR_INTERNAL_CAST(void *, buf);
	assert(p == buf);
	int *ip = JSTR_INTERNAL_CAST(int *, p);
	assert(ip == (int *)buf);
	unsigned long n = JSTR_INTERNAL_CAST(unsigned long, 44);
	assert(n == 44ul);
	return 0;
}
