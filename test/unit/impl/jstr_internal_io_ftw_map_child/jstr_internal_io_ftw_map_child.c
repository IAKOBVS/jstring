/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>

#include "jstr.h"
#include "io.h"

struct child_case {
	jstr_internal_io_ftw_state_ty child;
	jstr_internal_io_ftw_state_ty expected;
};

int
main(void)
{
	static const struct child_case cases[] = {
		{ JSTR_INTERNAL_IO_FTW_NEXT,          JSTR_INTERNAL_IO_FTW_NEXT  },
		{ JSTR_INTERNAL_IO_FTW_RECURSE,       JSTR_INTERNAL_IO_FTW_NEXT  },
		{ JSTR_INTERNAL_IO_FTW_SKIP_SIBLINGS, JSTR_INTERNAL_IO_FTW_NEXT  },
		{ JSTR_INTERNAL_IO_FTW_FINISH,        JSTR_INTERNAL_IO_FTW_NEXT  },
		{ JSTR_INTERNAL_IO_FTW_STOP,          JSTR_INTERNAL_IO_FTW_STOP  },
		{ JSTR_INTERNAL_IO_FTW_ERROR,         JSTR_INTERNAL_IO_FTW_ERROR }
	};
	size_t checked = 0;

	for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
		assert(jstr_internal_io_ftw_map_child(cases[i].child) == cases[i].expected);
		++checked;
	}

	assert(checked == sizeof cases / sizeof cases[0]);
	assert(jstr_internal_io_ftw_map_child((jstr_internal_io_ftw_state_ty)99) == JSTR_INTERNAL_IO_FTW_NEXT);
	return EXIT_SUCCESS;
}
