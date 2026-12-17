#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "regex.h"
#include "replace.h"
#include "rigor.h"

static char *
xnew(size_t cap)
{
	char *p = (char *)malloc(cap ? cap : 1);
	RCHECK(p != NULL);
	memset(p, 0xa5, cap ? cap : 1);
	return p;
}

static size_t
ref_rmnchr(char *out, const char *in, size_t sz, size_t start, char c, size_t n)
{
	size_t i;
	size_t o = 0;
	size_t changed = 0;

	if (start >= sz) {
		memcpy(out, in, sz + 1);
		return 0;
	}
	for (i = 0; i < sz; ++i) {
		if (i >= start && in[i] == c && changed < n) {
			++changed;
			continue;
		}
		out[o++] = in[i];
	}
	out[o] = '\0';
	return changed;
}

static size_t
ref_rplcn(char *out, const char *in, size_t sz, size_t start, const char *find, size_t find_len, const char *rplc, size_t rplc_len, size_t n)
{
	size_t i = 0;
	size_t o = 0;
	size_t changed = 0;

	if (start >= sz || find_len == 0) {
		memcpy(out, in, sz + 1);
		return 0;
	}
	while (i < sz) {
		if (i >= start && changed < n && i + find_len <= sz && memcmp(in + i, find, find_len) == 0) {
			memcpy(out + o, rplc, rplc_len);
			o += rplc_len;
			i += find_len;
			++changed;
		} else {
			out[o++] = in[i++];
		}
	}
	out[o] = '\0';
	return changed;
}

static void
check_result(const char *s, size_t sz, size_t cap, const char *want)
{
	RCHECK(cap == 0 || cap > sz);
	RCHECK_MEM(s, want, strlen(want) + 1);
}

int
main(void)
{

	static const size_t lens[] = { 0, 1, 2, 3, 15, 16, 17, 31, 32, 33, 64, 65 };
	static const size_t ns[] = { 0, 1, 2, (size_t)-1 };
	char in[80];
	char exp[512];
	jstr_twoway_ty t;
	jstr_re_ty re;
	jstr_re_ty zero;

	jstr_memmem_comp(&t, "a", 1);
	RCHECK_EQ(jstr_re_comp(&re, "a", 0), JSTR_RE_RET_NOERROR);
	RCHECK_EQ(jstr_re_comp(&zero, "x*", 0), JSTR_RE_RET_NOERROR);

	for (size_t k = 0; k < sizeof(lens) / sizeof(lens[0]); ++k) {
		const size_t len = lens[k];
		size_t starts[6];
		size_t nstarts = 0;

		for (size_t i = 0; i < len; ++i)
			in[i] = (char)('a' + ((i + k) % 3));
		in[len] = '\0';

		starts[nstarts++] = 0;
		if (len > 0) {
			starts[nstarts++] = len / 2;
			starts[nstarts++] = len - 1;
			starts[nstarts++] = len;
			starts[nstarts++] = len + 1;
			starts[nstarts++] = (size_t)-1;
		}

		for (size_t si = 0; si < nstarts; ++si) {
			const size_t start = starts[si];
			for (size_t ni = 0; ni < sizeof(ns) / sizeof(ns[0]); ++ni) {
				const size_t n = ns[ni];
				char *s;
				char *s2;
				char *s3;
				char *s4;
				size_t sz;
				size_t cap;
				size_t want_count;
				size_t ret;

				cap = len + 160;
				s = xnew(cap);
				s2 = xnew(cap);
				s3 = xnew(cap);
				s4 = xnew(cap);
				memcpy(s, in, len + 1);
				memcpy(s2, in, len + 1);
				memcpy(s3, in, len + 1);
				memcpy(s4, in, len + 1);

				want_count = ref_rmnchr(exp, in, len, start, 'a', n);
				sz = len;
				ret = jstr_rmnchr_len_from(s, &sz, start, 'a', n);
				RCHECK_EQ(ret, want_count);
				RCHECK_EQ(sz, len - want_count);
				check_result(s, sz, cap, exp);

				sz = len;
				ret = (size_t)jstr_re_rmn_from_exec(&re, &s2, &sz, &cap, start, 0, n);
				RCHECK_EQ(ret, want_count);
				RCHECK_EQ(sz, len - want_count);
				check_result(s2, sz, cap, exp);

				want_count = ref_rplcn(exp, in, len, start, "a", 1, "XY", 2, n);
				sz = len;
				ret = jstr_rplcn_len_from_exec(&t, &s3, &sz, &cap, start, "a", 1, "XY", 2, n);
				RCHECK_EQ(ret, want_count);
				check_result(s3, sz, cap, exp);

				sz = len;
				ret = (size_t)jstr_re_rplcn_len_from_exec(&re, &s4, &sz, &cap, start, "XY", 2, 0, n);
				RCHECK_EQ(ret, want_count);
				check_result(s4, sz, cap, exp);

				free(s);
				free(s2);
				free(s3);
				free(s4);
			}
		}
	}

	{
		char buf[] = "abc";
		char *s = buf;
		size_t sz = 3;
		size_t cap = sizeof(buf);
		jstr_re_off_ty ret = jstr_re_rmn_from_exec(&zero, &s, &sz, &cap, 0, 0, (size_t)-1);
		RCHECK(ret > 0);
		RCHECK_EQ(sz, 3);
		check_result(s, sz, cap, "abc");
	}

	jstr_re_free(&re);
	jstr_re_free(&zero);
	return EXIT_SUCCESS;
}

