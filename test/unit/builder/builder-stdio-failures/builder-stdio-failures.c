/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Drive the stdio error returns in jstr_debug() and jstr_io_println().
 *
 * A pipe write end is filled completely and made non-blocking. Freeing one
 * pipe slot and then writing (page - bytes) bytes leaves exactly `bytes`
 * bytes of room, so the stdio write that would exceed it fails with EAGAIN.
 * Each error branch is reached by choosing the cumulative byte count of the
 * writes that must succeed first. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "jstr.h"

/* Lengths of the individual writes performed by jstr_debug() for a jstr_ty
 * with size 3 and capacity 4, and by jstr_io_println() for a 3-byte string. */
static const size_t debug_seg[] = { 32, 13, 15, 10, 3, 2 };
static const size_t println_seg[] = { 3, 1 };

/* Leave exactly `free_space` bytes writable in a fresh pipe and return its
 * write end (non-blocking). The read end is returned through *rfd and must
 * stay open so that writes fail with EAGAIN instead of raising SIGPIPE. */
static int
pipe_with_free(int *rfd, size_t free_space)
{
	int p[2];
	assert(pipe(p) == 0);
	const int flags = fcntl(p[1], F_GETFL);
	assert(flags >= 0);
	assert(fcntl(p[1], F_SETFL, flags | O_NONBLOCK) == 0);
	char junk[4096];
	memset(junk, 'x', sizeof junk);
	while (write(p[1], junk, sizeof junk) > 0) {}
	char tmp[4096];
	assert(read(p[0], tmp, sizeof tmp) == (ssize_t)sizeof tmp);
	if (free_space < sizeof junk)
		assert(write(p[1], junk, sizeof junk - free_space) == (ssize_t)(sizeof junk - free_space));
	*rfd = p[0];
	return p[1];
}

static size_t
cum_before(const size_t *seg, size_t nseg, size_t idx)
{
	size_t sum = 0;
	for (size_t i = 0; i < idx; ++i)
		sum += seg[i];
	return sum;
}

static void
debug_fail_at(size_t idx)
{
	int rfd;
	const int wfd = pipe_with_free(&rfd, cum_before(debug_seg, JSTR_ARRAY_COUNT(debug_seg), idx));
	const int saved = dup(STDERR_FILENO);
	assert(saved >= 0);
	assert(dup2(wfd, STDERR_FILENO) == STDERR_FILENO);
	jstr_ty j = JSTR_INIT;
	j.data = "abc";
	j.size = 3;
	j.capacity = 4;
	assert(jstr_debug(&j) == JSTR_RET_ERR);
	assert(dup2(saved, STDERR_FILENO) == STDERR_FILENO);
	close(saved);
	clearerr(stderr);
	close(rfd);
	close(wfd);
}

static void
println_fail_at(size_t idx)
{
	int rfd;
	const int wfd = pipe_with_free(&rfd, cum_before(println_seg, JSTR_ARRAY_COUNT(println_seg), idx));
	FILE *fake = fdopen(wfd, "w");
	assert(fake);
	assert(setvbuf(fake, NULL, _IONBF, 0) == 0);
	FILE *saved = stdout;
	fflush(stdout);
	stdout = fake;
	jstr_ty j = JSTR_INIT;
	j.data = "abc";
	j.size = 3;
	j.capacity = 4;
	assert(jstr_io_println(&j) == JSTR_RET_ERR);
	stdout = saved;
	clearerr(fake);
	fclose(fake);
	close(rfd);
}

int
main(void)
{
	for (size_t i = 0; i < JSTR_ARRAY_COUNT(debug_seg); ++i)
		debug_fail_at(i);
	for (size_t i = 0; i < JSTR_ARRAY_COUNT(println_seg); ++i)
		println_fail_at(i);
	return EXIT_SUCCESS;
}
