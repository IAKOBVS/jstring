/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "jstr.h"

int
main(void)
{
	FILE *f = tmpfile();
	assert(f != NULL);
	const pid_t pid = fork();
	assert(pid >= 0);
	if (pid == 0) {
		assert(dup2(fileno(f), STDERR_FILENO) >= 0);
		errno = ENOENT;
		jstr_internal_errdie("die.c", 9, "fatal", "code=%d", 4);
		_exit(EXIT_SUCCESS);
	}
	int status = 0;
	assert(waitpid(pid, &status, 0) == pid);
	assert(WIFEXITED(status));
	assert(WEXITSTATUS(status) == EXIT_FAILURE);
	char out[512];
	rewind(f);
	assert(fgets(out, (int)sizeof out, f) != NULL);
	assert(strstr(out, "die.c:9:fatal(): errno (2)") != NULL);
	assert(strstr(out, "code=4") != NULL);
	fclose(f);
	return EXIT_SUCCESS;
}
