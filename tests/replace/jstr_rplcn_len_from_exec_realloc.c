/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../rigor.h"
#include "replace.h"

int
main(void)
{
	const char in[] = "aXbXc";
	char *s = (char *)malloc(sizeof(in));
	char *guard = (char *)malloc(4096);
	jstr_twoway_ty t;
	size_t sz = 5;
	size_t cap = sizeof(in);
	size_t ret;

	RCHECK(s != NULL);
	RCHECK(guard != NULL);
	memcpy(s, in, sizeof(in));
	jstr_memmem_comp(&t, "X", 1);
	ret = jstr_rplcn_len_from_exec(&t, &s, &sz, &cap, 1, "X", 1, "YY", 2, 2);
	RCHECK_EQ(ret, 2);
	RCHECK_EQ(sz, 7);
	RCHECK_MEM(s, "aYYbYYc", 8);
	free(guard);
	free(s);
	return EXIT_SUCCESS;
}
