/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include "../rigor.h"

int
main(void)
{
	jstr_twoway_ty t;
	static const char *const needles[] = { "a", "abc", "ababab", "abcdefghijklmnop" };

	for (size_t i = 0; i < sizeof(needles) / sizeof(needles[0]); ++i) {
		const size_t n = strlen(needles[i]);
		jstr_memmem_comp(&t, needles[i], n);
		RCHECK(jstr_twoway_get_len(&t) == n);
		jstr_twoway_set_len(&t, n + 1);
		RCHECK(jstr_twoway_get_len(&t) == n + 1);
	}
	return 0;
}
