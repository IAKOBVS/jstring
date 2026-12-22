/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Exercise the builder error returns that need allocation failure or an
 * invalid printf format: reserve()/reserveexact() failures and vsprintf()
 * failures in the asprintf/sprintf families. */

#include <assert.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>

#include "jstr.h"

/* Let the sanitizer allocator return NULL for deliberately impossible
 * allocations so the library error paths are observed instead of an abort. */
const char *
__asan_default_options(void)
{
	return "allocator_may_return_null=1";
}

const char *
__tsan_default_options(void)
{
	return "allocator_may_return_null=1";
}

static jstr_ret_ty
call_internal_cat(char **s, size_t *sz, size_t *cap, size_t arg_len, ...)
{
	va_list ap;
	va_start(ap, arg_len);
	jstr_ret_ty r = jstr_internal_cat(s, sz, cap, ap, arg_len);
	va_end(ap);
	return r;
}

#if !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
static void
limit_as_begin(struct rlimit *old)
{
	struct rlimit lim;
	assert(getrlimit(RLIMIT_AS, old) == 0);
	lim = *old;
	lim.rlim_cur = 256u * 1024u * 1024u;
	assert(setrlimit(RLIMIT_AS, &lim) == 0);
}

static void
limit_as_end(const struct rlimit *old)
{
	assert(setrlimit(RLIMIT_AS, old) == 0);
}
#endif

int
main(void)
{
	char *s = NULL;
	size_t sz = 0, cap = 0;

	/* reserve() failure: capacity arithmetic cannot be satisfied. */
	assert(jstr_append_len(&s, &sz, &cap, "x", SIZE_MAX / 2) == JSTR_RET_ERR);
	assert(call_internal_cat(&s, &sz, &cap, SIZE_MAX / 2, "x", NULL) == JSTR_RET_ERR);
	assert(jstr_pushbackn(&s, &sz, &cap, 'x', SIZE_MAX / 2) == JSTR_RET_ERR);
	assert(jstr_pushfrontn(&s, &sz, &cap, 'x', SIZE_MAX / 2) == JSTR_RET_ERR);
	assert(jstr_prepend_len(&s, &sz, &cap, "x", SIZE_MAX / 2) == JSTR_RET_ERR);
	assert(jstr_assign_len(&s, &sz, &cap, "x", SIZE_MAX / 2) == JSTR_RET_ERR);
	assert(jstr_assignnchr(&s, &sz, &cap, 'x', SIZE_MAX / 2) == JSTR_RET_ERR);
	assert(s == NULL && sz == 0 && cap == 0);

	/* reserve() argument overflow: *sz + len + 1 must not wrap. */
	assert(jstr_append_len(&s, &sz, &cap, "x", SIZE_MAX) == JSTR_RET_ERR);
	assert(call_internal_cat(&s, &sz, &cap, SIZE_MAX, "x", NULL) == JSTR_RET_ERR);
	assert(jstr_pushbackn(&s, &sz, &cap, 'x', SIZE_MAX) == JSTR_RET_ERR);
	assert(jstr_pushfrontn(&s, &sz, &cap, 'x', SIZE_MAX) == JSTR_RET_ERR);
	assert(jstr_prepend_len(&s, &sz, &cap, "x", SIZE_MAX) == JSTR_RET_ERR);
	assert(jstr_assign_len(&s, &sz, &cap, "x", SIZE_MAX) == JSTR_RET_ERR);
	assert(jstr_assignnchr(&s, &sz, &cap, 'x', SIZE_MAX) == JSTR_RET_ERR);
	{
		const jstr_cat_arg_ty args[] = {{"x", SIZE_MAX}};
		assert(jstr_cat(&s, &sz, &cap, args, 1) == JSTR_RET_ERR);
	}
	assert(s == NULL && sz == 0 && cap == 0);

	/* reserve() argument overflow for the single-byte appenders. */
	sz = SIZE_MAX;
	assert(jstr_pushback(&s, &sz, &cap, 'x') == JSTR_RET_ERR);
	assert(jstr_pushfront(&s, &sz, &cap, 'x') == JSTR_RET_ERR);
	sz = 0;

	/* reserve() failure for the single-byte appenders. */
	sz = SIZE_MAX / 2;
	assert(jstr_pushback(&s, &sz, &cap, 'x') == JSTR_RET_ERR);
	assert(jstr_pushfront(&s, &sz, &cap, 'x') == JSTR_RET_ERR);
	sz = 0;

	/* vsprintf_maxlen() failure: invalid format. */
	assert(jstr_asprintf(&s, &sz, &cap, "%") == JSTR_RET_ERR);
	assert(jstr_asprintf_append(&s, &sz, &cap, "%") == JSTR_RET_ERR);
	assert(jstr_asprintf_from(&s, &sz, &cap, 0, "%") == JSTR_RET_ERR);

	/* vsprintf() failure in the non-reserving variants. */
	{
		char *buf = malloc(8);
		assert(buf);
		s = buf; sz = 0; cap = 8;
		assert(jstr_sprintf(&s, &sz, &cap, "%") == JSTR_RET_ERR);
		s = buf; sz = 0; cap = 8;
		assert(jstr_sprintf_from(&s, &sz, &cap, 0, "%") == JSTR_RET_ERR);
		jstr_ty j = JSTR_INIT;
		j.data = buf; j.size = 0; j.capacity = 8;
		assert(jstr_sprintf_j(&j, "%") == JSTR_RET_ERR);
		j.data = buf; j.size = 0; j.capacity = 8;
		assert(jstr_sprintf_from_j(&j, 0, "%") == JSTR_RET_ERR);
		free(buf);
		s = NULL; sz = 0; cap = 0;
	}

	{
		jstr_ty j = JSTR_INIT;
		char *buf = malloc(8);
		assert(buf);
		j.data = buf; j.size = 0; j.capacity = 8;
		assert(jstr_asprintf_j(&j, "%") == JSTR_RET_ERR);
		assert(jstr_asprintf_append_j(&j, "%") == JSTR_RET_ERR);
		assert(jstr_asprintf_from_j(&j, 0, "%") == JSTR_RET_ERR);
		free(buf);
	}

#if !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
	/* reserveexact() failure: a valid but unsatisfiable format length. */
	{
		struct rlimit old;
		char *buf = malloc(8);
		assert(buf);
		limit_as_begin(&old);
		s = buf; sz = 0; cap = 8;
		assert(jstr_asprintf(&s, &sz, &cap, "%*d", 2000000000, 1) == JSTR_RET_ERR);
		s = buf; sz = 0; cap = 8;
		assert(jstr_asprintf_append(&s, &sz, &cap, "%*d", 2000000000, 1) == JSTR_RET_ERR);
		s = buf; sz = 0; cap = 8;
		assert(jstr_asprintf_from(&s, &sz, &cap, 0, "%*d", 2000000000, 1) == JSTR_RET_ERR);
		jstr_ty j = JSTR_INIT;
		j.data = buf; j.size = 0; j.capacity = 8;
		assert(jstr_asprintf_j(&j, "%*d", 2000000000, 1) == JSTR_RET_ERR);
		j.data = buf; j.size = 0; j.capacity = 8;
		assert(jstr_asprintf_append_j(&j, "%*d", 2000000000, 1) == JSTR_RET_ERR);
		j.data = buf; j.size = 0; j.capacity = 8;
		assert(jstr_asprintf_from_j(&j, 0, "%*d", 2000000000, 1) == JSTR_RET_ERR);
		limit_as_end(&old);
		free(buf);
	}
#endif

	return EXIT_SUCCESS;
}
