/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Direct test for the in-place regex eflags helper. The helper is static
 * inline inside the implementation-only section of include/regex.h. */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"
#include "regex.h"
#include "internal/inplace.h"

int
main(void)
{
	char buf[16] = "ab\ncd";
	size_t sz = 5;
	size_t cap = sizeof(buf);
	jstr_internal_inplace_it_ty it;
	jstr_re_ty preg;

	memset(&preg, 0, sizeof(preg));
	jstr_internal_inplace_init(&it, buf, &sz, &cap, 0, 5, JSTR_INPLACE_ZERO_NOOP);

	preg.cflags = 0;
	it.src_e = buf + 3;
	assert(jstr_internal_re_inplace_eflags(&it, buf, &preg, 0) == JSTR_RE_EF_NOTBOL);
	assert(jstr_internal_re_inplace_eflags(&it, buf, &preg, 0) == jstr_internal_re_notbol(buf, 3, 0));

	preg.cflags = JSTR_RE_CF_NEWLINE;
	it.src_e = buf + 3;
	assert(jstr_internal_re_inplace_eflags(&it, buf, &preg, 0) == 0);

	it.src_e = buf + 4;
	assert(jstr_internal_re_inplace_eflags(&it, buf, &preg, 0) == JSTR_RE_EF_NOTBOL);

	it.src_e = buf;
	assert(jstr_internal_re_inplace_eflags(&it, buf, &preg, 0) == 0);

	assert(jstr_internal_re_inplace_eflags(&it, buf, &preg, JSTR_RE_EF_NOTBOL | JSTR_RE_EF_NOTEOL) == (JSTR_RE_EF_NOTBOL | JSTR_RE_EF_NOTEOL));

	preg.cflags = 0;
	it.src_e = buf + 4;
	assert(jstr_internal_re_inplace_eflags(&it, buf, &preg, JSTR_RE_EF_NOTEOL) == (JSTR_RE_EF_NOTEOL | JSTR_RE_EF_NOTBOL));

	return EXIT_SUCCESS;
}
