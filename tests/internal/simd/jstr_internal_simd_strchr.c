/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../../test.h"
#include "../../rigor.h"
#include "internal/simd.h"

static void
check_one(const char *s, int c)
{
	char *const want = strchr(s, c);
	char *const got = jstr_internal_simd_strchr(s, c);
	assert(got == want);
	assert(want == NULL || (unsigned char)*want == (unsigned char)c);
}

int
main(void)
{
	{
		char buf[128];
		strcpy(buf, "abcabc");
		check_one(buf, 'b');
		check_one(buf, 'z');
		check_one(buf, 'a');
		check_one(buf, '\0');
	}

	{
		static const int chars[] = { 0, 'a', 'A', 'z', '0', '~', 0x7F, 0x80, 0xFF };
		char buf[2048];
		for (size_t li = 0; li < RIGOR_NLENS; ++li) {
			const size_t len = rigor_lens[li];
			if (!JSTR_TEST_SLOW && len > 128)
				continue;
			for (size_t pat = 0; pat < 4; ++pat) {
				for (size_t ci = 0; ci < sizeof(chars) / sizeof(chars[0]); ++ci) {
					if (pat == 0)
						memset(buf, 0, len + 1);
					else if (pat == 1)
						memset(buf, 0xFF, len + 1);
					else if (pat == 2)
						memset(buf, 'm', len + 1);
					else
						rigor_fill(buf, len, 0);
					buf[len] = '\0';
					check_one(buf, chars[ci]);
				}
			}
		}
	}

	{
		char aligned[256];
		memset(aligned, 0, sizeof aligned);
		for (size_t off = 0; off < 16; ++off) {
			char *s = aligned + off;
			memset(s, 'x', 32);
			s[32] = '\0';
			for (size_t pos = 0; pos <= 32; ++pos) {
				s[pos] = 'q';
				check_one(s, 'q');
				s[pos] = 'x';
			}
			assert(jstr_internal_simd_strchr(s, 'q') == NULL);
		}
	}

	return EXIT_SUCCESS;
}
