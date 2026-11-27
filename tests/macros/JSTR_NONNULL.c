/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stddef.h>

#include "jstr.h"

static int
nonnull(JSTR_NONNULL((1)) const void *p, JSTR_NONNULL((2)) const void *q)
{
	return p != NULL && q != NULL;
}

static int
firstonly(JSTR_NONNULL((1)) const void *p)
{
	return p != NULL;
}

int
main(void)
{
	int x = 0;
	int y = 0;
	assert(nonnull(&x, &y));
	assert(firstonly(&x));
	assert(nonnull("a", "b"));
	return 0;
}
