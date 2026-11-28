/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../rigor.h"
#include "regex.h"

int
main(void)
{
	jstr_re_ty re;
	char buf[64];
	char *s = buf;
	size_t sz = 5;
	size_t cap = sizeof(buf);
	jstr_re_off_ty ret;

	RCHECK_EQ(jstr_re_comp(&re, "a", 0), JSTR_RE_RET_NOERROR);
	memset(buf, 0, sizeof(buf));
	memcpy(buf, "aXbXc", 5);
	ret = jstr_internal_re_rplcn_backref_len_from_exec(&re, &s, &sz, &cap, 0, "x", SIZE_MAX / 2, 0, 1, 2, 0);
	RCHECK(ret < 0);
	RCHECK_EQ(sz, 5);
	RCHECK_EQ(cap, sizeof(buf));
	RCHECK_MEM(buf, "aXbXc", 6);
	jstr_re_free(&re);
	return EXIT_SUCCESS;
}
