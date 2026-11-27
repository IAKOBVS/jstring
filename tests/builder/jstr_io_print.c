/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../test.h"

static void
reset_capture(FILE *f)
{
	fflush(stdout);
	rewind(f);
	assert(ftruncate(fileno(f), 0) == 0);
}

static size_t
read_capture(FILE *f, char *out, size_t cap)
{
	fflush(stdout);
	rewind(f);
	const size_t n = fread(out, 1, cap - 1, f);
	out[n] = '\0';
	return n;
}

int
main(void)
{
	setvbuf(stdout, NULL, _IONBF, 0);
	jstr_ty j = JSTR_INIT;
	assert(jstr_assign_len(&j.data, &j.size, &j.capacity, "abc", 3) == JSTR_RET_SUCC);

	FILE *f = tmpfile();
	assert(f != NULL);
	const int saved = dup(STDOUT_FILENO);
	assert(saved >= 0);
	assert(dup2(fileno(f), STDOUT_FILENO) >= 0);
	char out[64];

	reset_capture(f);
	assert(jstr_io_print(&j) == JSTR_RET_SUCC);
	assert(read_capture(f, out, sizeof out) == 3);
	assert(memcmp(out, "abc", 3) == 0);

	jstr_ty e = JSTR_INIT;
	reset_capture(f);
	assert(jstr_io_print(&e) == JSTR_RET_SUCC);
	assert(read_capture(f, out, sizeof out) == 0);

	assert(jstr_assign_len(&j.data, &j.size, &j.capacity, "a\0b", 3) == JSTR_RET_SUCC);
	reset_capture(f);
	assert(jstr_io_print(&j) == JSTR_RET_SUCC);
	assert(read_capture(f, out, sizeof out) == 3);
	assert(memcmp(out, "a\0b", 3) == 0);

	{
		char big[4096];
		jstr_ty b = JSTR_INIT;
		memset(big, 'q', sizeof big);
		assert(jstr_assign_len(&b.data, &b.size, &b.capacity, big, sizeof big) == JSTR_RET_SUCC);
		reset_capture(f);
		assert(jstr_io_print(&b) == JSTR_RET_SUCC);
		char got[4097];
		assert(read_capture(f, got, sizeof got) == sizeof big);
		assert(memcmp(got, big, sizeof big) == 0);
		jstr_free_j(&b);
	}

	assert(dup2(saved, STDOUT_FILENO) >= 0);
	close(saved);
	fclose(f);

	{
		char big[4096];
		memset(big, 'q', sizeof big);
		assert(jstr_assign_len(&j.data, &j.size, &j.capacity, big, sizeof big) == JSTR_RET_SUCC);
		const int full = open("/dev/full", O_WRONLY);
		assert(full >= 0);
		const int saved2 = dup(STDOUT_FILENO);
		assert(saved2 >= 0);
		assert(dup2(full, STDOUT_FILENO) >= 0);
		assert(jstr_io_print(&j) == JSTR_RET_ERR);
		assert(dup2(saved2, STDOUT_FILENO) >= 0);
		clearerr(stdout);
		close(saved2);
		close(full);
	}

	jstr_free_j(&j);
	jstr_free_j(&e);
	return EXIT_SUCCESS;
}
