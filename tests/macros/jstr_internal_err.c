/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "jstr.h"

int
main(void)
{
	FILE *f = tmpfile();
	assert(f != NULL);
	const int saved = dup(STDERR_FILENO);
	assert(saved >= 0);
	assert(dup2(fileno(f), STDERR_FILENO) >= 0);
	errno = EDOM;
	assert(jstr_internal_err("err.c", 23, "check", "n=%d s=%s", 7, "ok") == -1);
	fflush(stderr);
	assert(dup2(saved, STDERR_FILENO) >= 0);
	close(saved);
	char out[512];
	rewind(f);
	assert(fgets(out, (int)sizeof out, f) != NULL);
	assert(strstr(out, "err.c:23:check(): errno (33)") != NULL);
	assert(strstr(out, "n=7 s=ok") != NULL);
	fclose(f);

	{
		const int ro = open("/dev/null", O_RDONLY);
		assert(ro >= 0);
		const int saved2 = dup(STDERR_FILENO);
		assert(saved2 >= 0);
		assert(dup2(ro, STDERR_FILENO) >= 0);
		assert(jstr_internal_err("err.c", 1, "check", "%d", 1) == -1);
		assert(dup2(saved2, STDERR_FILENO) >= 0);
		close(saved2);
		close(ro);
	}
	return EXIT_SUCCESS;
}
