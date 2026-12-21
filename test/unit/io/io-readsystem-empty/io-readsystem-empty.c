/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* jstr_io_readsystem() with a command that produces no output: popen()
 * succeeds but the first fread() hits EOF, so the function closes the
 * stream and reports an error. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdlib.h>

#include "jstr.h"
#include "io.h"

int
main(void)
{
	char *s = NULL;
	size_t sz = 0, cap = 0;
	assert(jstr_io_readsystem(&s, &sz, &cap, "true") == JSTR_RET_ERR);
	assert(sz == 0);
	free(s);
	return EXIT_SUCCESS;
}
