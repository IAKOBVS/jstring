/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Short-circuit edges of jstr_internal_io_isbinarysignature(): every prefix
 * of the ELF and UTF-8 BOM signatures that matches partially, plus the
 * sz == 3 path that jumps straight to the BOM check. */

#include <assert.h>
#include <stddef.h>

#include "jstr.h"
#include "io.h"

static int
sig(const unsigned char *b, size_t n)
{
	return jstr_internal_io_isbinarysignature((const char *)b, n);
}

int
main(void)
{
	{
		const unsigned char b[] = { 0x7F, 'X', 'L', 'F' };
		assert(sig(b, sizeof b) == -1);
	}
	{
		const unsigned char b[] = { 0x7F, 'E', 'X', 'F' };
		assert(sig(b, sizeof b) == -1);
	}
	{
		const unsigned char b[] = { 0x7F, 'E', 'L', 'X' };
		assert(sig(b, sizeof b) == -1);
	}
	{
		const unsigned char b[] = { 0xEF, 'X', 0xBF, 0 };
		assert(sig(b, sizeof b) == -1);
	}
	{
		const unsigned char b[] = { 0xEF, 0xBB, 'X', 0 };
		assert(sig(b, sizeof b) == -1);
	}
	{
		/* sz == 3 takes the check_utf path without an ELF comparison. */
		const unsigned char b[] = { 0xEF, 0xBB, 'X' };
		assert(sig(b, sizeof b) == -1);
	}
	{
		const unsigned char b[] = { 0xEF, 0xBB, 0xBF };
		assert(sig(b, sizeof b) == 0);
	}
	return 0;
}
