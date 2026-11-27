/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Regression: backreference replacement starting at a nonzero offset must
 * keep NOTBOL relative to the absolute buffer base across reserve/realloc,
 * and must OR the caller's eflags into each iteration. */

#define __STDC_NO_VLA__ 1

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#include "../rigor.h"
#include "regex.h"

static void
fill(jstr_ty *r)
{
	r->size = 0;
	RCHECK(!jstr_chk(jstr_assign_len(jstr_struct(r), jstr_literal("a\nb\nb"))));
	RCHECK(!jstr_chk(jstr_shrink_to_fit(&r->data, &r->size, &r->capacity)));
	RCHECK_EQ(r->size, sizeof("a\nb\nb") - 1);
}

static jstr_re_off_ty
run(jstr_re_ty *re, jstr_ty *r, int eflags)
{
	return jstr_internal_re_rplcn_backref_len_from_exec(re, jstr_struct(r), 1,
	                                            jstr_literal("[\\1]"), eflags,
	                                            2, (size_t)-1, 1);
}

int
main(void)
{
	jstr_ty r = JSTR_INIT;
	jstr_re_ty re;

	RCHECK(!jstr_re_chkcomp(jstr_re_comp(&re, "\\(b\\)", JSTR_RE_CF_NEWLINE)));

	fill(&r);
	RCHECK_EQ(run(&re, &r, 0), 2);
	RCHECK_EQ(r.size, sizeof("a\n[b]\n[b]") - 1);
	RCHECK_MEM(r.data, "a\n[b]\n[b]", r.size);
	RCHECK_EQ(r.data[r.size], '\0');

	fill(&r);
	RCHECK_EQ(run(&re, &r, JSTR_RE_EF_NOTBOL), 2);
	RCHECK_EQ(r.size, sizeof("a\n[b]\n[b]") - 1);
	RCHECK_MEM(r.data, "a\n[b]\n[b]", r.size);
	RCHECK_EQ(r.data[r.size], '\0');

	jstr_re_free(&re);
	jstr_free_j(&r);
	return EXIT_SUCCESS;
}
