/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "jstr.h"

static void
capture_start(FILE **out, int *saved)
{
	fflush(stderr);
	*out = tmpfile();
	assert(*out);
	*saved = dup(STDERR_FILENO);
	assert(*saved >= 0);
	assert(dup2(fileno(*out), STDERR_FILENO) >= 0);
	setvbuf(stderr, NULL, _IONBF, 0);
}

static void
capture_end(FILE **out, int *saved, char *buf, size_t bufsz)
{
	fflush(stderr);
	assert(dup2(*saved, STDERR_FILENO) >= 0);
	close(*saved);
	rewind(*out);
	assert(fgets(buf, bufsz, *out));
	fclose(*out);
}

int
main(void)
{
	char buf[1024];
	FILE *out;
	int saved;
	int r;

	errno = 0;
	capture_start(&out, &saved);
	r = jstr_err("test error %d\n", 1);
	capture_end(&out, &saved, buf, sizeof buf);
	assert(r == -1);
	assert(strstr(buf, "test error 1"));
	assert(strstr(buf, "errno (0):"));

	errno = ENOENT;
	capture_start(&out, &saved);
	r = jstr_err("%s", "plain message");
	capture_end(&out, &saved, buf, sizeof buf);
	assert(r == -1);
	assert(strstr(buf, "plain message"));
	assert(strstr(buf, "errno (2):"));

	errno = 0;
	capture_start(&out, &saved);
	r = jstr_err("%s", "");
	capture_end(&out, &saved, buf, sizeof buf);
	assert(r == -1);
	assert(strstr(buf, "errno (0):"));
	return EXIT_SUCCESS;
}
