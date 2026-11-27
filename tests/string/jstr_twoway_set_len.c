/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include "../rigor.h"

int
main(void)
{
	jstr_twoway_ty t;
	static const size_t lens[] = { 0, 1, 2, 15, 16, 4095, 4096, SIZE_MAX };

	for (size_t i = 0; i < sizeof(lens) / sizeof(lens[0]); ++i) {
		jstr_twoway_set_len(&t, lens[i]);
		RCHECK(jstr_twoway_get_len(&t) == lens[i]);
	}
	jstr_twoway_set_len(&t, 7);
	RCHECK(jstr_twoway_get_len(&t) == 7);
	return 0;
}
