/* SPDX-License-Identifier: MIT */

#include "bench.h"

#include "../include/regex.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFLEN 200000
#define GAP    63

static char *buf;
static size_t buf_sz;
static size_t buf_cap;
static char *pristine;
static char *naive_buf;
static size_t naive_cap;
static jstr_re_ty preg;

/* Naive out-of-place reference: run the same regex and build the result in a
 * separate buffer, expanding \1 once per backref in the template. */
static size_t
naive_backref_replace(const char *in, size_t sz, const char *tmpl, size_t nmatch)
{
	size_t o = 0;
	size_t pos = 0;
	int prev_zero = 1;
	regmatch_t rm[JSTR_RE_NMATCH_MAX];

	for (;;) {
		if (pos == sz && !prev_zero)
			break;
		if (pos > sz)
			break;
		const int eflags = pos ? REG_NOTBOL : 0;
		if (jstr_re_exec_len(&preg, in + pos, sz - pos, nmatch, rm, eflags) != JSTR_RE_RET_NOERROR)
			break;
		const size_t ms = pos + (size_t)rm[0].rm_so;
		const size_t me = pos + (size_t)rm[0].rm_eo;
		memcpy(naive_buf + o, in + pos, ms - pos);
		o += ms - pos;
		for (const char *p = tmpl; *p; ++p) {
			if (*p == '\\' && p[1] >= '0' && p[1] <= '9') {
				const size_t d = (size_t)(p[1] - '0');
				++p;
				if (d < nmatch && rm[d].rm_so >= 0) {
					const size_t gl = (size_t)(rm[d].rm_eo - rm[d].rm_so);
					memcpy(naive_buf + o, in + pos + rm[d].rm_so, gl);
					o += gl;
				}
			} else {
				naive_buf[o++] = *p;
			}
		}
		prev_zero = (me == ms);
		if (ms == me && me < sz) {
			naive_buf[o++] = in[me];
			pos = me + 1;
		} else {
			pos = me;
		}
	}
	memcpy(naive_buf + o, in + pos, sz - pos);
	o += sz - pos;
	naive_buf[o] = '\0';
	return o;
}

static void
reset(void)
{
	memcpy(buf, pristine, BUFLEN + 1);
	buf_sz = BUFLEN;
}

static size_t
b_jstr_re_rplcall_backref(void *dummy)
{
	size_t cs = 0;

	for (size_t i = 0; i < 20; i++) {
		reset();
		cs += (size_t)jstr_re_rplcall_backref_len_exec(&preg, &buf, &buf_sz, &buf_cap, "\\1\\1\\1\\1\\1", 10, 0, 2);
		buf[0] ^= 1;
	}
	return cs;
}

static size_t
b_naive_backref_replace(void *dummy)
{
	size_t cs = 0;

	for (size_t i = 0; i < 20; i++) {
		reset();
		cs += naive_backref_replace(buf, BUFLEN, "\\1\\1\\1\\1\\1", 2);
		buf[0] ^= 1;
	}
	return cs;
}

int
main(void)
{
	buf_cap = BUFLEN + 1024;
	buf = malloc(buf_cap);
	assert(buf);
	for (size_t i = 0; i < BUFLEN; ++i)
		buf[i] = ((i % (GAP + 1)) == GAP) ? (char)('0' + (i / (GAP + 1)) % 10) : 'a';
	buf[BUFLEN] = '\0';
	pristine = malloc(BUFLEN + 1);
	assert(pristine);
	memcpy(pristine, buf, BUFLEN + 1);
	naive_cap = (BUFLEN / (GAP + 1)) * 5 + BUFLEN + 1;
	naive_buf = malloc(naive_cap);
	assert(naive_buf);
	assert(jstr_re_comp(&preg, "\\([0-9]\\)", 0) == JSTR_RE_RET_NOERROR);

	RUN(b_jstr_re_rplcall_backref, 0);
	RUN(b_naive_backref_replace, 0);

	jstr_re_free(&preg);
	free(naive_buf);
	free(pristine);
	free(buf);
	return 0;
}
