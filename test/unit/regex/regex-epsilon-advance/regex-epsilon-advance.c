/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Zero-length regex matches on a non-empty subject exercise the in-place
 * iterator's zero-advance path: after an empty match the iterator copies
 * one byte forward so it cannot loop forever. Covers both the removal
 * (jstr_re_rmn_exec) and backreference-replacement
 * (jstr_re_rplcall_backref_len_exec) callers.
 *
 * Two more POSIX/sed rules are covered here: an empty match at the end is
 * counted once, and an empty match directly after a non-empty match is
 * skipped. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <regex.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"
#include "regex.h"

/* Replace every match through the backref path and check the count and
 * result. */
static void
expect_rp(const char *pat, const char *hay, const char *rpl, size_t n, size_t changed, const char *expected)
{
	jstr_re_ty re = JSTR_INIT;
	char buf[32];
	char *s = buf;
	size_t sz = strlen(hay), cap = sizeof buf;

	assert(sz < sizeof buf);
	memcpy(buf, hay, sz + 1);
	assert(jstr_re_comp(&re, pat, 0) == JSTR_RE_RET_NOERROR);
	assert(jstr_re_rplcn_backref_len_exec(&re, &s, &sz, &cap, rpl, strlen(rpl), 0, 10, n) == (jstr_re_off_ty)changed);
	assert(sz == strlen(expected));
	assert(memcmp(s, expected, sz) == 0);
	jstr_re_free(&re);
}

/* Remove every match and check the count and result. */
static void
expect_rm(const char *pat, const char *hay, size_t n, size_t changed, const char *expected)
{
	jstr_re_ty re = JSTR_INIT;
	char buf[32];
	char *s = buf;
	size_t sz = strlen(hay), cap = sizeof buf;

	assert(sz < sizeof buf);
	memcpy(buf, hay, sz + 1);
	assert(jstr_re_comp(&re, pat, 0) == JSTR_RE_RET_NOERROR);
	assert(jstr_re_rmn_exec(&re, &s, &sz, &cap, 0, n) == (jstr_re_off_ty)changed);
	assert(sz == strlen(expected));
	assert(memcmp(s, expected, sz) == 0);
	jstr_re_free(&re);
}

int
main(void)
{
	jstr_re_ty re = JSTR_INIT;
	char buf[16];
	char *s;
	size_t sz, cap;

	assert(jstr_re_comp(&re, "a*", 0) == JSTR_RE_RET_NOERROR);

	/* Two empty matches: each carries one byte forward, so the text is
	 * unchanged and both matches are counted. */
	strcpy(buf, "bbb");
	s = buf;
	sz = 3;
	cap = sizeof buf;
	assert(jstr_re_rmn_exec(&re, &s, &sz, &cap, 0, 2) == 2);
	assert(sz == 3);
	assert(memcmp(s, "bbb", 3) == 0);

	/* Exhausting every position yields one match per byte plus one at
	 * the end. */
	strcpy(buf, "bbb");
	s = buf;
	sz = 3;
	cap = sizeof buf;
	assert(jstr_re_rmn_exec(&re, &s, &sz, &cap, 0, 7) == 4);
	assert(sz == 3);
	assert(memcmp(s, "bbb", 3) == 0);

	/* Replacement at every empty match inserts the text between the
	 * carried-forward bytes. */
	strcpy(buf, "bbb");
	s = buf;
	sz = 3;
	cap = sizeof buf;
	assert(jstr_re_rplcall_backref_len_exec(&re, &s, &sz, &cap, "X", 1, 0, 2) == 4);
	assert(sz == 7);
	assert(memcmp(s, "XbXbXbX", 7) == 0);

	/* `$` matches once at the end: the empty match at end is not repeated. */
	expect_rm("$", "abc", (size_t)-1, 1, "abc");
	expect_rp("$", "abc", "X", (size_t)-1, 1, "abcX");
	expect_rp("$", "abc", "\\0X", (size_t)-1, 1, "abcX");
	expect_rp("$", "", "X", (size_t)-1, 1, "X");

	/* An empty match directly after a non-empty one is skipped:
	 * b* on abc yields empty, b, (skipped), empty. */
	expect_rm("b*", "abc", (size_t)-1, 3, "ac");
	expect_rp("b*", "abc", "X", (size_t)-1, 3, "XaXcX");

	/* Controls: all-empty patterns keep one match per position. */
	expect_rp("x*", "abc", "X", (size_t)-1, 4, "XaXbXcX");
	expect_rp("a*", "bbb", "X", (size_t)-1, 4, "XbXbXbX");
	expect_rp("c*", "abc", "X", (size_t)-1, 3, "XaXbX");

	/* A tight capacity forces the rebuild path to grow before writing. */
	{
		jstr_re_ty re2 = JSTR_INIT;
		char *heap = malloc(4);
		char *hs = heap;
		size_t hsz = 3, hcap = 4;

		assert(heap != NULL);
		memcpy(heap, "abc", 4);
		assert(jstr_re_comp(&re2, "$", 0) == JSTR_RE_RET_NOERROR);
		assert(jstr_re_rplcn_backref_len_exec(&re2, &hs, &hsz, &hcap, "\\0X", 3, 0, 10, (size_t)-1) == 1);
		assert(hsz == 4);
		assert(memcmp(hs, "abcX", 4) == 0);
		assert(hcap > hsz);
		jstr_re_free(&re2);
		free(hs);
	}

	jstr_re_free(&re);
	return EXIT_SUCCESS;
}
