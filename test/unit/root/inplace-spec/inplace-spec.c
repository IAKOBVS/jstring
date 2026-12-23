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

static void
check_result(const char *s, size_t sz, size_t cap, const char *want)
{
	RCHECK(cap == 0 || cap > sz);
	RCHECK_EQ(sz, strlen(want));
	RCHECK_MEM(s, want, strlen(want) + 1);
}

static void
fill_input(char *in, size_t len, size_t seed)
{
	for (size_t i = 0; i < len; ++i)
		in[i] = (char)('a' + ((i + seed) % 3));
	in[len] = '\0';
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

static size_t
ref_rmspn(char *out, const char *in, size_t sz, size_t start, const char *reject)
{
	size_t o = 0;
	size_t changed = 0;

	if (start >= sz) {
		memcpy(out, in, sz + 1);
		return 0;
	}
	for (size_t i = 0; i < sz; ++i) {
		if (i >= start && strchr(reject, in[i]) != NULL) {
			++changed;
			continue;
		}
		out[o++] = in[i];
	}
	out[o] = '\0';
	return changed;
}

static size_t
ref_backrefcpy(char *out, size_t o, const char *tmpl, size_t tmpl_len, const regmatch_t *rm, size_t nmatch, const char *base)
{
	for (size_t i = 0; i < tmpl_len; ++i) {
		if (tmpl[i] == '\\' && i + 1 < tmpl_len && tmpl[i + 1] >= '0' && tmpl[i + 1] <= '9') {
			const size_t d = (size_t)(tmpl[i + 1] - '0');
			if (d < nmatch && rm[d].rm_so >= 0)
				for (regoff_t k = rm[d].rm_so; k < rm[d].rm_eo; ++k)
					out[o++] = base[k];
			++i;
		} else {
			out[o++] = tmpl[i];
		}
	}
	return o;
}

/* Naive index-based regex replace/remove mirroring the iterator's
 * ZERO_ADVANCE policy: after a zero-length match one byte is kept, and a
 * match that starts at the end is consumed once and ends the scan. Like
 * POSIX sed, an empty match directly after a non-empty match is skipped. */
static size_t
ref_re_run(char *out, const char *in, size_t sz, const regex_t *reg, size_t start, size_t n, const char *rplc, size_t rplc_len, size_t nmatch, int backref)
{
	regmatch_t rm[JSTR_RE_NMATCH_MAX];
	size_t pos = start;
	size_t o = 0;
	size_t changed = 0;
	size_t prev_end = (size_t)-1;

	if (start > sz || n == 0) {
		memcpy(out, in, sz + 1);
		return 0;
	}
	memcpy(out, in, start);
	o = start;
	for (;;) {
		/* The previous match already ended at the end: stop. */
		if (pos == sz && prev_end == sz)
			break;
		if (pos > sz)
			break;
		const int eflags = pos ? REG_NOTBOL : 0;
		if (regexec(reg, in + pos, nmatch, rm, eflags) != 0)
			break;
		const size_t ms = pos + (size_t)rm[0].rm_so;
		const size_t me = pos + (size_t)rm[0].rm_eo;
		/* An empty match adjacent to the previous non-empty match is
		 * skipped: keep one byte and search again. */
		if (ms == me && ms == pos && prev_end == pos) {
			if (pos == sz)
				break;
			out[o++] = in[pos++];
			continue;
		}
		const int mae = (pos == sz);
		memcpy(out + o, in + pos, ms - pos);
		o += ms - pos;
		if (backref)
			o = ref_backrefcpy(out, o, rplc, rplc_len, rm, nmatch, in + pos);
		else {
			memcpy(out + o, rplc, rplc_len);
			o += rplc_len;
		}
		++changed;
		prev_end = me;
		if (ms == me && me < sz) {
			out[o++] = in[me];
			pos = me + 1;
		} else {
			pos = me;
		}
		if (mae)
			break;
		if (changed == n)
			break;
	}
	memcpy(out + o, in + pos, sz - pos);
	o += sz - pos;
	out[o] = '\0';
	return changed;
}

static size_t
start_at(size_t start_i, size_t len)
{
	if (start_i == 0)
		return 0;
	if (start_i == 1)
		return len / 2;
	return len > 1 ? len - 1 : 0;
}

int
main(void)
{

	static const size_t lens[] = { 0, 1, 2, 3, 15, 16, 17, 31, 32, 33, 64, 65 };
	static const size_t ns[] = { 0, 1, 2, (size_t)-1 };
	char in[80];
	char exp[1024];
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

		fill_input(in, len, k);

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

	/* Multi-byte needles with shrinking, equal, and growing replacements,
	 * plus the plain removal sweep over the same needles. */
	{
		static const char *const finds[] = { "a", "ab", "aa", "abc" };
		static const size_t find_lens[] = { 1, 2, 2, 3 };
		static const char *const rplcs[] = { "", "X", "XY", "XYZ" };
		static const size_t rplc_lens[] = { 0, 1, 2, 3 };
		static const size_t lens2[] = { 0, 1, 2, 3, 15, 16, 17, 32 };

		for (size_t fi = 0; fi < sizeof(finds) / sizeof(finds[0]); ++fi) {
			jstr_memmem_comp(&t, finds[fi], find_lens[fi]);
			for (size_t ri = 0; ri < sizeof(rplcs) / sizeof(rplcs[0]); ++ri) {
				for (size_t k = 0; k < sizeof(lens2) / sizeof(lens2[0]); ++k) {
					const size_t len = lens2[k];
					fill_input(in, len, k + fi);
					for (size_t si = 0; si < 3; ++si) {
						const size_t start = start_at(si, len);
						for (size_t ni = 0; ni < sizeof(ns) / sizeof(ns[0]); ++ni) {
							const size_t n = ns[ni];
							size_t cap = len + 200;
							char *s = xnew(cap);
							char *s2 = xnew(cap);
							size_t sz = len;
							size_t ret;
							size_t want;

							memcpy(s, in, len + 1);
							sz = len;
							want = ref_rplcn(exp, in, len, start, finds[fi], find_lens[fi], rplcs[ri], rplc_lens[ri], n);
							ret = jstr_rplcn_len_from_exec(&t, &s, &sz, &cap, start, finds[fi], find_lens[fi], rplcs[ri], rplc_lens[ri], n);
							RCHECK_EQ(ret, want);
							check_result(s, sz, cap, exp);

							memcpy(s2, in, len + 1);
							sz = len;
							want = ref_rplcn(exp, in, len, start, finds[fi], find_lens[fi], "", 0, n);
							ret = jstr_rmn_len_from_exec(&t, s2, &sz, start, finds[fi], find_lens[fi], n);
							RCHECK_EQ(ret, want);
							check_result(s2, sz, cap, exp);

							free(s);
							free(s2);
						}
					}
				}
			}
		}
	}

	/* Reject-set removal: run-wise and char-wise variants must agree. */
	{
		static const char *const rejects[] = { "a", "ab", "bc", "abc", "xyz" };
		static const size_t lens2[] = { 0, 1, 2, 3, 15, 16, 17, 32 };

		for (size_t ri = 0; ri < sizeof(rejects) / sizeof(rejects[0]); ++ri) {
			for (size_t k = 0; k < sizeof(lens2) / sizeof(lens2[0]); ++k) {
				const size_t len = lens2[k];
				fill_input(in, len, k + ri);
				for (size_t si = 0; si < 3; ++si) {
					const size_t start = start_at(si, len);
					size_t cap = len + 8;
					char *s = xnew(cap);
					char *s2 = xnew(cap);
					size_t sz = len;
					size_t want = ref_rmspn(exp, in, len, start, rejects[ri]);
					size_t ret;

					memcpy(s, in, len + 1);
					ret = jstr_rmallspn_from(s, &sz, start, rejects[ri]);
					RCHECK_EQ(ret, want);
					check_result(s, sz, cap, exp);

					memcpy(s2, in, len + 1);
					sz = len;
					ret = jstr_stripspn_from(s2, &sz, start, rejects[ri]);
					RCHECK_EQ(ret, want);
					check_result(s2, sz, cap, exp);

					free(s);
					free(s2);
				}
			}
		}
	}

	/* jstr_rmnchr_from (strchrnul-based) agrees with the memchr variant. */
	{
		static const char chars[] = { 'a', 'b', 'c' };
		static const size_t lens2[] = { 0, 1, 2, 3, 16, 17 };

		for (size_t ci = 0; ci < sizeof(chars); ++ci) {
			for (size_t k = 0; k < sizeof(lens2) / sizeof(lens2[0]); ++k) {
				const size_t len = lens2[k];
				fill_input(in, len, k + ci);
				for (size_t si = 0; si < 3; ++si) {
					const size_t start = start_at(si, len);
					for (size_t ni = 0; ni < sizeof(ns) / sizeof(ns[0]); ++ni) {
						const size_t n = ns[ni];
						size_t cap = len + 8;
						char *s = xnew(cap);
						size_t sz = len;
						memcpy(s, in, len + 1);
						const size_t want = ref_rmnchr(exp, in, len, start, chars[ci], n);
						const size_t ret = jstr_rmnchr_from(s, &sz, start, chars[ci], n);
						RCHECK_EQ(ret, want);
						check_result(s, sz, cap, exp);
						free(s);
					}
				}
			}
		}
	}

	/* Regex sweep: zero-width-capable and non-empty patterns, removal and
	 * literal replacement, over start offsets and match limits. */
	{
		static const char *const pats[] = { "a", "a*", "b*", "ab", "[ab]*", "x" };
		static const size_t lens2[] = { 0, 1, 2, 3, 15, 16, 17, 32 };

		for (size_t pi = 0; pi < sizeof(pats) / sizeof(pats[0]); ++pi) {
			jstr_re_ty pre;
			RCHECK_EQ(jstr_re_comp(&pre, pats[pi], 0), JSTR_RE_RET_NOERROR);
			for (size_t k = 0; k < sizeof(lens2) / sizeof(lens2[0]); ++k) {
				const size_t len = lens2[k];
				fill_input(in, len, k + pi);
				for (size_t si = 0; si < 3; ++si) {
					const size_t start = start_at(si, len);
					for (size_t ni = 0; ni < sizeof(ns) / sizeof(ns[0]); ++ni) {
						const size_t n = ns[ni];
						size_t cap = len + 200;
						char *s = xnew(cap);
						size_t sz = len;
						size_t want;
						size_t ret;

						memcpy(s, in, len + 1);
						want = ref_re_run(exp, in, len, &pre.reg, start, n, "", 0, 1, 0);
						ret = (size_t)jstr_re_rmn_from_exec(&pre, &s, &sz, &cap, start, 0, n);
						RCHECK_EQ(ret, want);
						check_result(s, sz, cap, exp);

						memcpy(s, in, len + 1);
						sz = len;
						want = ref_re_run(exp, in, len, &pre.reg, start, n, "XY", 2, 1, 0);
						ret = (size_t)jstr_re_rplcn_len_from_exec(&pre, &s, &sz, &cap, start, "XY", 2, 0, n);
						RCHECK_EQ(ret, want);
						check_result(s, sz, cap, exp);

						free(s);
					}
				}
			}
			jstr_re_free(&pre);
		}
	}

	/* Backreference replacement across zero-width and non-empty groups. */
	{
		static const char *const pats[] = { "\\([ab]\\)", "\\([ab]*\\)", "\\(a*\\)" };
		static const size_t lens2[] = { 0, 1, 2, 3, 16 };

		for (size_t pi = 0; pi < sizeof(pats) / sizeof(pats[0]); ++pi) {
			jstr_re_ty pre;
			RCHECK_EQ(jstr_re_comp(&pre, pats[pi], 0), JSTR_RE_RET_NOERROR);
			for (size_t k = 0; k < sizeof(lens2) / sizeof(lens2[0]); ++k) {
				const size_t len = lens2[k];
				fill_input(in, len, k + pi);
				for (size_t si = 0; si < 2; ++si) {
					const size_t start = start_at(si, len);
					for (size_t ni = 0; ni < sizeof(ns) / sizeof(ns[0]); ++ni) {
						const size_t n = ns[ni];
						size_t cap = len + 200;
						char *s = xnew(cap);
						size_t sz = len;
						memcpy(s, in, len + 1);
						const size_t want = ref_re_run(exp, in, len, &pre.reg, start, n, "\\1\\1", 4, 2, 1);
						const size_t ret = (size_t)jstr_re_rplcn_backref_len_from_exec(&pre, &s, &sz, &cap, start, "\\1\\1", 4, 0, 2, n);
						RCHECK_EQ(ret, want);
						check_result(s, sz, cap, exp);
						free(s);
					}
				}
			}
			jstr_re_free(&pre);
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
