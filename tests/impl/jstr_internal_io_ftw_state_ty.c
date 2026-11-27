/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>

#include "jstr.h"
#include "io.h"

int
main(void)
{
	const jstr_internal_io_ftw_state_ty states[] = {
		JSTR_INTERNAL_IO_FTW_NEXT,
		JSTR_INTERNAL_IO_FTW_RECURSE,
		JSTR_INTERNAL_IO_FTW_SKIP_SIBLINGS,
		JSTR_INTERNAL_IO_FTW_STOP,
		JSTR_INTERNAL_IO_FTW_ERROR,
		JSTR_INTERNAL_IO_FTW_FINISH
	};

	for (size_t i = 0; i < sizeof states / sizeof states[0]; ++i)
		assert((int)states[i] == (int)i);
	assert(JSTR_INTERNAL_IO_FTW_NEXT != JSTR_INTERNAL_IO_FTW_FINISH);
	assert(JSTR_INTERNAL_IO_FTW_STOP != JSTR_INTERNAL_IO_FTW_ERROR);
	assert(JSTR_INTERNAL_IO_FTW_FINISH > JSTR_INTERNAL_IO_FTW_ERROR);
	return EXIT_SUCCESS;
}
