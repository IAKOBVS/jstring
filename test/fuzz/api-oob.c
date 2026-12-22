/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com>
 *
 * Coverage-guided fuzz harness for the public API surface most prone to
 * out-of-bounds access:
 *
 *   - jstr_rev_len                 (include/string.h)
 *   - jstr_strstrnul_len           (include/string.h)
 *   - jstr_append_len / jstr_assign_len (include/builder.h)
 *   - jstr_rplc_len                (include/replace.h)
 *   - jstr_re_rplcn_len_exec       (include/regex.h)
 *
 * The task brief calls the last two jstr_replace/jstr_re_replace; the
 * public names are jstr_rplc_len and jstr_re_rplcn_len_exec.
 *
 * Build modes:
 *   -DFUZZ_LIBFUZZER : libFuzzer entry point (LLVMFuzzerTestOneInput)
 *   default          : standalone driver with built-in unit-test seeds
 *
 * See test/fuzz/README.md for the exact commands.
 */

#ifndef _XOPEN_SOURCE
#	define _XOPEN_SOURCE 700
#endif

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Include the modules in dependency order so that every implementation
 * block is emitted in this TU (the aggregate jstr.h alone leaves some of
 * them to the shared library because of include guards). */
#include "ctype.h"
#include "stdstring.h"
#include "string.h"
#include "replace.h"
#include "regex.h"
#include "builder.h"
#include "itoa.h"
#include "jstr.h"

enum {
	MAXS = 64,
	MAXR = 16,
	PAD = 32,
	MAXOPS = 4
};

enum op {
	OP_REV = 0,
	OP_STRSTRNUL = 1,
	OP_BUILDER = 2,
	OP_RPLC = 3,
	OP_RE_RPLC = 4,
	OP_COUNT = 5
};

struct fz {
	const unsigned char *p;
	size_t n;
};

static unsigned
fz_byte(struct fz *f)
{
	if (f->n == 0)
		return 0;
	f->n--;
	return *f->p++;
}

static size_t
fz_range(struct fz *f, size_t max)
{
	return (size_t)fz_byte(f) % (max + 1);
}

/* Copy a length-prefixed slice.  no_nul maps embedded NULs away for APIs
 * whose contract requires NUL-free char* arguments. */
static size_t
fz_slice(struct fz *f, char *dst, size_t max, int no_nul)
{
	size_t len = fz_range(f, max);
	for (size_t i = 0; i < len; ++i) {
		unsigned b = fz_byte(f);
		if (no_nul && b == 0)
			b = 'x';
		dst[i] = (char)b;
	}
	dst[len] = '\0';
	return len;
}

static void *
ref_memmem(const void *hs, size_t hl, const void *ne, size_t nl)
{
	if (nl == 0)
		return (void *)hs;
	if (nl > hl)
		return NULL;
	const unsigned char *h = (const unsigned char *)hs;
	const unsigned char *n = (const unsigned char *)ne;
	for (size_t i = 0; i + nl <= hl; ++i)
		if (memcmp(h + i, n, nl) == 0)
			return (void *)(h + i);
	return NULL;
}

static void
op_rev(struct fz *f)
{
	char src[MAXS + PAD], buf[MAXS + PAD];
	size_t len = fz_slice(f, src, MAXS, 0);
	memset(buf, 0xAA, sizeof(buf));
	memcpy(buf, src, len);
	jstr_rev_len(buf, len);
	for (size_t i = 0; i < len; ++i)
		assert(buf[i] == src[len - 1 - i]);
	/* bytes past the logical length are untouched */
	for (size_t i = len; i < sizeof(buf); ++i)
		assert((unsigned char)buf[i] == 0xAA);
	jstr_rev_len(buf, len);
	assert(memcmp(buf, src, len) == 0);
}

static void
op_strstrnul(struct fz *f)
{
	char hs[MAXS + PAD], ne[MAXS + PAD];
	size_t hl = fz_slice(f, hs, MAXS, 0);
	size_t nl = fz_slice(f, ne, MAXS, 0);
	char *r = jstr_strstrnul_len(hs, hl, ne, nl);
	void *o = ref_memmem(hs, hl, ne, nl);
	assert(r != NULL);
	assert(r >= hs && r <= hs + hl);
	if (o != NULL) {
		assert((void *)r == o);
		assert((size_t)(r - hs) + nl <= hl);
		assert(memcmp(r, ne, nl) == 0);
	} else {
		assert(r == hs + hl);
	}
}

static void
op_builder(struct fz *f)
{
	char *s = NULL;
	size_t sz = 0, cap = 0;
	char ref[4 * MAXS + PAD];
	size_t rl = 0;
	ref[0] = '\0';

	for (int k = 0; k < MAXOPS; ++k) {
		char src[MAXS + PAD];
		size_t sl = fz_slice(f, src, MAXS, 0);
		int append = (int)(fz_byte(f) & 1);
		if (append) {
			assert(jstr_append_len(&s, &sz, &cap, src, sl) == JSTR_RET_SUCC);
			memcpy(ref + rl, src, sl);
			rl += sl;
		} else {
			assert(jstr_assign_len(&s, &sz, &cap, src, sl) == JSTR_RET_SUCC);
			rl = sl;
			memcpy(ref, src, sl);
		}
		ref[rl] = '\0';
		assert(sz == rl);
		assert(cap > sz);
		assert(s != NULL);
		assert(s[sz] == '\0');
		assert(memcmp(s, ref, sz) == 0);
	}
	free(s);
}

static size_t
ref_rplc_first(char *dst, const char *src, size_t sl, const char *find, size_t fl, const char *rplc, size_t rl, int *found)
{
	*found = 0;
	if (sl == 0 || fl == 0) {
		memcpy(dst, src, sl);
		dst[sl] = '\0';
		return sl;
	}
	const char *p = (const char *)ref_memmem(src, sl, find, fl);
	if (p == NULL) {
		memcpy(dst, src, sl);
		dst[sl] = '\0';
		return sl;
	}
	size_t off = (size_t)(p - src);
	memcpy(dst, src, off);
	memcpy(dst + off, rplc, rl);
	memcpy(dst + off + rl, src + off + fl, sl - off - fl);
	size_t n = sl - fl + rl;
	dst[n] = '\0';
	*found = 1;
	return n;
}

static void
op_rplc(struct fz *f)
{
	char src[MAXS + PAD], find[MAXR + PAD], rplc[MAXR + PAD], want[2 * MAXS + PAD];
	size_t sl = fz_slice(f, src, MAXS, 1);
	size_t fl = fz_slice(f, find, MAXR, 1);
	size_t rl = fz_slice(f, rplc, MAXR, 1);

	char *s = NULL;
	size_t sz = 0, cap = 0;
	assert(jstr_assign_len(&s, &sz, &cap, src, sl) == JSTR_RET_SUCC);
	int found = 0;
	size_t wl = ref_rplc_first(want, src, sl, find, fl, rplc, rl, &found);
	int ret = jstr_rplc_len(&s, &sz, &cap, find, fl, rplc, rl);
	assert(ret == found);
	assert(sz == wl);
	assert(cap > sz);
	assert(s[sz] == '\0');
	assert(memcmp(s, want, wl) == 0);
	free(s);

	/* Multi-replace: invariant-only oracle (the reference is covered by
	 * test/unit/fuzz/replace-substr); this drives the 125-line
	 * jstr_rplcn_len_from_exec growth/in-place paths under ASan. */
	size_t nn = fz_range(f, 5);
	s = NULL;
	sz = cap = 0;
	assert(jstr_assign_len(&s, &sz, &cap, src, sl) == JSTR_RET_SUCC);
	size_t rn = jstr_rplcn_len(&s, &sz, &cap, find, fl, rplc, rl, nn);
	if (rn != (size_t)-1) {
		assert(rn <= nn);
		assert(cap > sz);
		assert(s[sz] == '\0');
		assert(sz == strlen(s));
	}
	free(s);
}

static const char *const re_patterns[] = {
	"[a-c]+",
	"[0-9]+",
	"ab|cd",
	"a.c",
	"[^x]+",
	"(ab)+",
};
enum { RE_PATTERNS = sizeof(re_patterns) / sizeof(re_patterns[0]) };

static void
op_re_rplc(struct fz *f)
{
	char src[MAXS + PAD], rplc[MAXR + PAD], want[MAXS + 8 * MAXR + PAD];
	size_t sl = fz_slice(f, src, MAXS, 1);
	size_t rl = fz_slice(f, rplc, MAXR, 1);
	size_t n = fz_range(f, 5);
	const char *pat = re_patterns[fz_range(f, RE_PATTERNS - 1)];

	jstr_re_ty re = { 0 };
	if (jstr_re_comp(&re, pat, REG_EXTENDED) != JSTR_RE_RET_NOERROR)
		return;

	char *s = NULL;
	size_t sz = 0, cap = 0;
	assert(jstr_assign_len(&s, &sz, &cap, src, sl) == JSTR_RET_SUCC);
	jstr_re_off_ty ret = jstr_re_rplcn_len_exec(&re, &s, &sz, &cap, rplc, rl, 0, n);

	size_t off = 0, last = 0, out = 0, count = 0;
	while (n != 0 && count < n && off <= sl) {
		regmatch_t rm;
		if (jstr_re_search_len(&re, src + off, sl - off, &rm, 0) != JSTR_RE_RET_NOERROR)
			break;
		size_t so = off + (size_t)rm.rm_so;
		size_t eo = off + (size_t)rm.rm_eo;
		if (eo == so) {
			if (so >= sl)
				break;
			off = so + 1;
			continue;
		}
		memcpy(want + out, src + last, so - last);
		out += so - last;
		memcpy(want + out, rplc, rl);
		out += rl;
		++count;
		last = eo;
		off = eo;
	}
	memcpy(want + out, src + last, sl - last);
	out += sl - last;
	want[out] = '\0';

	assert((size_t)ret == count);
	assert(sz == out);
	assert(cap > sz);
	assert(s[sz] == '\0');
	assert(memcmp(s, want, out) == 0);
	free(s);
	jstr_re_free(&re);
}

static void
run_input(const unsigned char *data, size_t size)
{
	struct fz f = { data, size };
	unsigned op = fz_byte(&f) % OP_COUNT;

	switch (op) {
	case OP_REV:
		op_rev(&f);
		break;
	case OP_STRSTRNUL:
		op_strstrnul(&f);
		break;
	case OP_BUILDER:
		op_builder(&f);
		break;
	case OP_RPLC:
		op_rplc(&f);
		break;
	case OP_RE_RPLC:
		op_re_rplc(&f);
		break;
	default:
		break;
	}
}

/* Seeds mirror existing unit cases: test/unit/string/jstr_rev_len,
 * test/unit/string/jstr_strstrnul_len, test/unit/builder/jstr_append_len,
 * test/unit/builder/jstr_assign_len, test/unit/replace (rplc tests),
 * test/unit/regex (rplc tests), test/unit/fuzz/replace-substr. */
static const unsigned char seed_rev_hello[] = { OP_REV, 5, 'h', 'e', 'l', 'l', 'o' };
static const unsigned char seed_rev_empty[] = { OP_REV, 0 };
static const unsigned char seed_strstr[] = { OP_STRSTRNUL, 6, 'a', 'b', 'c', 'a', 'b', 'c', 3, 'a', 'b', 'c' };
static const unsigned char seed_strstr_miss[] = { OP_STRSTRNUL, 5, 'a', 'b', 'c', 'd', 'e', 2, 'z', 'z' };
static const unsigned char seed_strstr_empty[] = { OP_STRSTRNUL, 4, 'a', 'b', 'c', 'd', 0 };
static const unsigned char seed_builder_append[] = { OP_BUILDER, 5, 'h', 'e', 'l', 'l', 'o', 1, 6, ' ', 'w', 'o', 'r', 'l', 'd', 1 };
static const unsigned char seed_builder_assign[] = { OP_BUILDER, 5, 'h', 'e', 'l', 'l', 'o', 1, 5, 'w', 'o', 'r', 'l', 'd', 0, 0, 0 };
static const unsigned char seed_rplc[] = { OP_RPLC, 11, 'h', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd', 5, 'w', 'o', 'r', 'l', 'd', 5, 't', 'h', 'e', 'r', 'e' };
static const unsigned char seed_rplc_nomatch[] = { OP_RPLC, 3, 'a', 'b', 'c', 2, 'z', 'z', 1, 'Q' };
static const unsigned char seed_rplc_empty_find[] = { OP_RPLC, 3, 'a', 'b', 'c', 0, 1, 'Q' };
static const unsigned char seed_re_rplc[] = { OP_RE_RPLC, 8, 'a', 'b', '1', '2', 'c', 'd', '3', '4', 1, '#', 2, 1 };
static const unsigned char seed_re_rplc_rm[] = { OP_RE_RPLC, 6, 'a', 'a', 'b', 'b', 'c', 'c', 0, 3, 0 };

static const unsigned char *const seeds[] = {
	seed_rev_hello,
	seed_rev_empty,
	seed_strstr,
	seed_strstr_miss,
	seed_strstr_empty,
	seed_builder_append,
	seed_builder_assign,
	seed_rplc,
	seed_rplc_nomatch,
	seed_rplc_empty_find,
	seed_re_rplc,
	seed_re_rplc_rm,
};
enum { SEEDS = sizeof(seeds) / sizeof(seeds[0]) };

static void
seed_sizes(size_t *sizes)
{
	/* Lengths are computed by re-deriving the slice layout: the first byte
	 * is the op, and the rest is consumed by fz_slice/fz_byte, so simply
	 * scan each seed until its recorded tail is exhausted.  The arrays
	 * above are fully explicit, so their sizeof is the exact size. */
	sizes[0] = sizeof(seed_rev_hello);
	sizes[1] = sizeof(seed_rev_empty);
	sizes[2] = sizeof(seed_strstr);
	sizes[3] = sizeof(seed_strstr_miss);
	sizes[4] = sizeof(seed_strstr_empty);
	sizes[5] = sizeof(seed_builder_append);
	sizes[6] = sizeof(seed_builder_assign);
	sizes[7] = sizeof(seed_rplc);
	sizes[8] = sizeof(seed_rplc_nomatch);
	sizes[9] = sizeof(seed_rplc_empty_find);
	sizes[10] = sizeof(seed_re_rplc);
	sizes[11] = sizeof(seed_re_rplc_rm);
}

#ifndef FUZZ_LIBFUZZER

static uint32_t
xs32(uint32_t *st)
{
	uint32_t x = *st;
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	*st = x;
	return x;
}

static void
run_random(uint32_t *st, size_t iterations)
{
	unsigned char buf[256];
	for (size_t i = 0; i < iterations; ++i) {
		size_t len = (size_t)(xs32(st) % sizeof(buf));
		for (size_t j = 0; j < len; ++j)
			buf[j] = (unsigned char)xs32(st);
		if (len == 0)
			buf[len++] = (unsigned char)xs32(st);
		run_input(buf, len);
	}
}

int
main(int argc, char **argv)
{
	size_t sizes[SEEDS];
	seed_sizes(sizes);

	if (argc == 3 && strcmp(argv[1], "--dump-seeds") == 0) {
		for (size_t i = 0; i < SEEDS; ++i) {
			char path[1024];
			snprintf(path, sizeof(path), "%s/seed-%02zu", argv[2], i);
			FILE *fp = fopen(path, "wb");
			if (fp == NULL)
				return 1;
			fwrite(seeds[i], 1, sizes[i], fp);
			fclose(fp);
		}
		return 0;
	}

	size_t iterations = 256;
	uint32_t state = 1;
	for (int i = 1; i + 1 < argc; i += 2) {
		if (strcmp(argv[i], "--iterations") == 0)
			iterations = (size_t)strtoul(argv[i + 1], NULL, 0);
		else if (strcmp(argv[i], "--seed") == 0)
			state = (uint32_t)strtoul(argv[i + 1], NULL, 0);
	}

	for (size_t i = 0; i < SEEDS; ++i)
		run_input(seeds[i], sizes[i]);
	run_random(&state, iterations);
	fputs("fuzz-api-oob: ok\n", stderr);
	return 0;
}

#else

int
LLVMFuzzerTestOneInput(const unsigned char *data, size_t size)
{
	if (size == 0)
		return 0;
	run_input(data, size);
	return 0;
}

#endif
