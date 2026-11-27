/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../../test.h"

#define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_musl_func_name_probe
#define JSTR_IMPLEMENTATION 1
#include "internal/musl/twoway.h"
#undef JSTR_IMPLEMENTATION

int
main(void)
{
	const unsigned char hs[] = "abcabdabc";
	const unsigned char needle[] = "abd";

	assert(jstr_internal_musl_func_name_probe(hs, 9, needle, 3) == hs + 3);
	assert(jstr_internal_musl_func_name_probe(hs, 2, needle, 3) == NULL);
	assert(jstr_internal_musl_func_name_probe(hs, 9, (const unsigned char *)"xyz", 3) == NULL);
	assert(jstr_internal_musl_func_name_probe(hs, 0, (const unsigned char *)"a", 1) == NULL);
	return EXIT_SUCCESS;
}
