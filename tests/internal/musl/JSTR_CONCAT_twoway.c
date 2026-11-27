/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../../test.h"

#define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_twoway_probe
#define JSTR_IMPLEMENTATION 1
#include "internal/musl/twoway.h"
#undef JSTR_IMPLEMENTATION

static char *
twoway_ref(const char *hs, size_t hs_len, const char *ne, size_t ne_len)
{
	if (ne_len > hs_len)
		return NULL;
	for (size_t i = 0; i + ne_len <= hs_len; ++i)
		if (!memcmp(hs + i, ne, ne_len))
			return (char *)(hs + i);
	return NULL;
}

static void
check(const char *hs, size_t hs_len, const char *ne, size_t ne_len)
{
	jstr_internal_twoway_ty t;
	jstr_twoway_probe_comp(&t, (const unsigned char *)ne, ne_len);
	char *const got = jstr_twoway_probe_exec(&t, (const unsigned char *)hs, hs_len,
	                                         (const unsigned char *)ne, ne_len);
	char *const want = twoway_ref(hs, hs_len, ne, ne_len);
	assert(got == want);
	assert(got == NULL || (size_t)(got - hs) + ne_len <= hs_len);
}

int
main(void)
{
	static const char *const needles[] = { "a", "ab", "aaa", "abab", "abcabd", "abcdefg" };
	unsigned char hs[160];

	for (size_t hi = 0; hi < sizeof hs; ++hi)
		hs[hi] = (unsigned char)('a' + (hi % 3));
	hs[21] = 'z';
	hs[22] = 'x';
	hs[47] = 'a';
	hs[48] = 'b';
	hs[49] = 'c';
	hs[50] = 'a';
	hs[51] = 'b';
	hs[52] = 'd';

	for (size_t ni = 0; ni < sizeof(needles) / sizeof(needles[0]); ++ni) {
		const size_t ne_len = strlen(needles[ni]);
		for (size_t hs_len = 0; hs_len <= sizeof hs; ++hs_len) {
			check((const char *)hs, hs_len, needles[ni], ne_len);
		}
	}
	check("abc", 0, "a", 1);
	check("abc", 3, "abcd", 4);
	return EXIT_SUCCESS;
}
