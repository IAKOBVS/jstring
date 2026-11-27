/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../test.h"

int
main(void)
{
	struct {
		char buf[8];
		char guard[8];
	} x;
	memset(&x, 0xA5, sizeof x);
	memcpy(x.buf, "hi", 2);
	char *p = jstr_pushbackn_len_unsafe_p(x.buf, 2, 'z', 3);
	assert(p == x.buf + 5);
	assert(memcmp(x.buf, "hizzz", 5) == 0);
	for (size_t i = 0; i < sizeof x.guard; ++i)
		assert((unsigned char)x.guard[i] == 0xA5);

	char *p0 = jstr_pushbackn_len_unsafe_p(x.buf, 5, 'q', 0);
	assert(p0 == x.buf + 5);
	assert(memcmp(x.buf, "hizzz", 5) == 0);

	char *p1 = jstr_pushbackn_len_unsafe_p(x.buf, 5, 'w', 1);
	assert(p1 == x.buf + 6);
	assert(x.buf[5] == 'w');
	assert((unsigned char)x.buf[6] == 0xA5);

	char *p2 = jstr_pushbackn_len_unsafe_p(x.buf, 6, 'v', 2);
	assert(p2 == x.buf + 8);
	assert(x.buf[6] == 'v');
	assert(x.buf[7] == 'v');

	char buf[4];
	memset(buf, 0x5a, sizeof buf);
	char *pf = jstr_pushbackn_len_unsafe_p(buf, 0, 'a', 4);
	assert(pf == buf + 4);
	assert(memcmp(buf, "aaaa", 4) == 0);

	return EXIT_SUCCESS;
}
