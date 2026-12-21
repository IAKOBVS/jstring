/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Initial and growth reserve failures of jstr_io_readstdin, forced through the
 * test-only allocation-failure harness (scripts/coverage with
 * JSTR_ALLOCFAIL=1). The test skips itself when the harness is not built in.
 *
 * - Initial reserve: s/sz/cap are all zero, so the first reserve must fail.
 * - Growth reserve: cap is already large enough for the first read; the
 *   doubling reserve after the buffer fills up must fail and leave the buffer
 *   pointer and capacity untouched. */

#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "jstr.h"
#include "io.h"
#include "allocfail.h"

static int saved_in = -1;

static void
feed_stdin(const char *data, size_t len)
{
	int p[2];
	assert(pipe(p) == 0);
	assert(write(p[1], data, len) == (ssize_t)len);
	close(p[1]);
	saved_in = dup(STDIN_FILENO);
	assert(saved_in >= 0);
	assert(dup2(p[0], STDIN_FILENO) == STDIN_FILENO);
	close(p[0]);
}

static void
restore_stdin(void)
{
	assert(dup2(saved_in, STDIN_FILENO) == STDIN_FILENO);
	close(saved_in);
	saved_in = -1;
}

int
main(void)
{
	if (!jstr_test_allocfail_enabled())
		return EXIT_SUCCESS;

	char input[100];
	memset(input, 'x', sizeof input);

	/* Initial reserve failure: the buffer stays NULL/0. */
	feed_stdin(input, sizeof input);
	{
		char *s = NULL;
		size_t sz = 0, cap = 0;
		jstr_test_alloc_fail_after(0);
		assert(jstr_io_readstdin(&s, &sz, &cap) == JSTR_RET_ERR);
		assert(s == NULL && sz == 0 && cap == 0);
		jstr_test_alloc_reset();
	}
	restore_stdin();

	/* Growth reserve failure: cap (JSTR_MIN_CAP) fits the first read, the
	 * doubling reserve fails. The pointer, capacity, and already-read bytes
	 * are unchanged. */
	feed_stdin(input, sizeof input);
	{
		char *s = malloc(JSTR_MIN_CAP);
		char *const s0 = s;
		size_t sz = 0, cap = JSTR_MIN_CAP;
		assert(s);
		jstr_test_alloc_fail_after(0);
		assert(jstr_io_readstdin(&s, &sz, &cap) == JSTR_RET_ERR);
		assert(s == s0 && cap == JSTR_MIN_CAP);
		assert(sz == JSTR_MIN_CAP - 1);
		assert(memcmp(s, input, sz) == 0);
		jstr_test_alloc_reset();
		free(s);
	}
	restore_stdin();

	return EXIT_SUCCESS;
}
