#define _XOPEN_SOURCE 700
#include "regex.h"
#include <stdio.h>
#include <string.h>

static int failures;

static void
check_rp(const char *label, const char *pat, const char *hay, const char *rpl, size_t n, const char *expected)
{
	jstr_re_ty re = JSTR_INIT;
	char buf[64];
	char *s = buf;
	size_t sz = strlen(hay), cap = sizeof buf;

	memcpy(buf, hay, sz + 1);
	if (jstr_re_chkcomp(jstr_re_comp(&re, pat, REG_EXTENDED))) {
		printf("FAIL %-34s could not compile /%s/\n", label, pat);
		++failures;
		return;
	}
	jstr_re_off_ty changed = jstr_re_rplcn_len_exec(&re, &s, &sz, &cap, rpl, strlen(rpl), 0, n);
	(void)changed;
	jstr_re_free(&re);
	if (sz == strlen(expected) && memcmp(s, expected, sz) == 0) {
		printf("PASS %-34s \"%s\"\n", label, s);
	} else {
		printf("FAIL %-34s expected \"%s\", got \"%s\"\n", label, expected, s);
		++failures;
	}
}

static void
check_rp_br(const char *label, const char *pat, const char *hay, const char *rpl, size_t n, const char *expected)
{
	jstr_re_ty re = JSTR_INIT;
	char buf[64];
	char *s = buf;
	size_t sz = strlen(hay), cap = sizeof buf;
	jstr_re_off_ty changed;

	memcpy(buf, hay, sz + 1);
	if (jstr_re_chkcomp(jstr_re_comp(&re, pat, REG_EXTENDED))) {
		printf("FAIL %-34s could not compile /%s/\n", label, pat);
		++failures;
		return;
	}
	changed = jstr_re_rplcn_backref_len_exec(&re, &s, &sz, &cap, rpl, strlen(rpl), 0, 10, n);
	(void)changed;
	jstr_re_free(&re);
	if (sz == strlen(expected) && memcmp(s, expected, sz) == 0) {
		printf("PASS %-34s \"%s\"\n", label, s);
	} else {
		printf("FAIL %-34s expected \"%s\", got \"%s\" (sz=%zu)\n", label, expected, s, sz);
		++failures;
	}
}

static void
check_rm(const char *label, const char *pat, const char *hay, size_t n, size_t expected_changed)
{
	jstr_re_ty re = JSTR_INIT;
	char buf[64];
	char *s = buf;
	size_t sz = strlen(hay), cap = sizeof buf;
	jstr_re_off_ty changed;

	memcpy(buf, hay, sz + 1);
	if (jstr_re_chkcomp(jstr_re_comp(&re, pat, REG_EXTENDED))) {
		printf("FAIL %-34s could not compile /%s/\n", label, pat);
		++failures;
		return;
	}
	changed = jstr_re_rmn_exec(&re, &s, &sz, &cap, 0, n);
	jstr_re_free(&re);
	if ((size_t)changed == expected_changed) {
		printf("PASS %-34s changed=%zu\n", label, (size_t)changed);
	} else {
		printf("FAIL %-34s expected changed=%zu, got changed=%zu\n", label, expected_changed, (size_t)changed);
		++failures;
	}
}

int
main(void)
{
	/* sed reference: printf abc | sed 's/$/X/g'  ->  abcX */
	check_rp("$ -> X on abc", "$", "abc", "X", (size_t)-1, "abcX");
	/* sed reference: $ has one match; removal count */
	check_rm("$ removed from abc", "$", "abc", (size_t)-1, 1);
	/* sed reference: b* -> X on abc gives XaXcX */
	check_rp("b* -> X on abc", "b*", "abc", "X", (size_t)-1, "XaXcX");
	/* backreference variant of the same end match: \0 is the empty match */
	check_rp_br("$ -> \\0X on abc (backref)", "$", "abc", "\\0X", (size_t)-1, "abcX");
	/* controls that already match sed */
	check_rp("x* -> X on abc", "x*", "abc", "X", (size_t)-1, "XaXbXcX");
	check_rp("a* -> X on bbb", "a*", "bbb", "X", (size_t)-1, "XbXbXbX");
	check_rp("c* -> X on abc", "c*", "abc", "X", (size_t)-1, "XaXbX");
	return failures ? 1 : 0;
}
