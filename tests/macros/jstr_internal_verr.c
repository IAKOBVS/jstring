/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "jstr.h"

static int
call_verr(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	const int r = jstr_internal_verr("file.c", 17, "func", fmt, ap);
	va_end(ap);
	return r;
}

static void
read_stream(FILE *f, char *out, size_t cap)
{
	rewind(f);
	assert(fgets(out, (int)cap, f) != NULL);
}

int
main(void)
{
	FILE *f = tmpfile();
	assert(f != NULL);
	const int saved = dup(STDERR_FILENO);
	assert(saved >= 0);
	assert(dup2(fileno(f), STDERR_FILENO) >= 0);
	errno = EINVAL;
	assert(call_verr("value=%d", 5) == 0);
	fflush(stderr);
	assert(dup2(saved, STDERR_FILENO) >= 0);
	close(saved);
	char out[512];
	read_stream(f, out, sizeof out);
	assert(strstr(out, "file.c:17:func(): errno (22)") != NULL);
	assert(strstr(out, "value=5") != NULL);
	fclose(f);

	{
		const int ro = open("/dev/null", O_RDONLY);
		assert(ro >= 0);
		const int saved2 = dup(STDERR_FILENO);
		assert(saved2 >= 0);
		assert(dup2(ro, STDERR_FILENO) >= 0);
		assert(jstr_internal_err("file.c", 1, "func", "x=%d", 1) != 0);
		assert(dup2(saved2, STDERR_FILENO) >= 0);
		close(saved2);
		close(ro);
	}
	return EXIT_SUCCESS;
}
