/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include "../rigor.h"

static void
set_fields(char **data, size_t *size, size_t *cap, char *p, size_t n, size_t c)
{
	RCHECK(data != NULL && *data != NULL);
	RCHECK(size != NULL && cap != NULL);
	*data = p;
	*size = n;
	*cap = c;
}

int
main(void)
{
	char buf[8] = "abcdefg";
	jstr_ty j = { buf, 3, 7 };
	jstr_ty *const jp = &j;

	set_fields(jstr_struct(jp), buf + 1, 4, 8);
	RCHECK(j.data == buf + 1);
	RCHECK(j.size == 4);
	RCHECK(j.capacity == 8);

	set_fields(jstr_struct(&j), buf, 0, 0);
	RCHECK(j.data == buf);
	RCHECK(j.size == 0);
	RCHECK(j.capacity == 0);

	{
		jstr_literal_ty lit = jstr_literal_init("xyz");
		RCHECK(lit.data != NULL);
		RCHECK(lit.size == 3);
		RCHECK_STR(lit.data, "xyz");
	}
	return 0;
}
