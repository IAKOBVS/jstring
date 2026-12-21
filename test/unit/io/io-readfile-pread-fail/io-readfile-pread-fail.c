/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* jstr_io_readfile() when pread() fails: O_WRONLY makes lseek() and the
 * reserve succeed but the subsequent pread() return EBADF. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "jstr.h"
#include "io.h"

int
main(void)
{
	char path[] = "/tmp/jstr_pread_fail_XXXXXX";
	const int fd = mkstemp(path);
	assert(fd >= 0);
	assert(write(fd, "abc", 3) == 3);
	assert(close(fd) == 0);

	char *s = NULL;
	size_t sz = 0, cap = 0;
	assert(jstr_io_readfile(&s, &sz, &cap, path, O_WRONLY) == JSTR_RET_ERR);
	free(s);
	assert(unlink(path) == 0);
	return EXIT_SUCCESS;
}
