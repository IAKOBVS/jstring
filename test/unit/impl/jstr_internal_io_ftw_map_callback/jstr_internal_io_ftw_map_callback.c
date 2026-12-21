/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stdlib.h>

#include "jstr.h"
#include "io.h"

struct map_case {
	int ret;
	int actionretval;
	int at_root;
	jstr_internal_io_ftw_state_ty on_continue;
	jstr_internal_io_ftw_state_ty expected;
};

int
main(void)
{
	static const struct map_case cases[] = {
		{ 0,                             0, 0, JSTR_INTERNAL_IO_FTW_NEXT,    JSTR_INTERNAL_IO_FTW_NEXT          },
		{ 0,                             0, 1, JSTR_INTERNAL_IO_FTW_RECURSE, JSTR_INTERNAL_IO_FTW_RECURSE       },
		{ -1,                            0, 0, JSTR_INTERNAL_IO_FTW_NEXT,    JSTR_INTERNAL_IO_FTW_ERROR         },
		{ -1,                            0, 1, JSTR_INTERNAL_IO_FTW_RECURSE, JSTR_INTERNAL_IO_FTW_ERROR         },
		{ JSTR_IO_FTW_RET_CONTINUE,      1, 0, JSTR_INTERNAL_IO_FTW_NEXT,    JSTR_INTERNAL_IO_FTW_NEXT          },
		{ JSTR_IO_FTW_RET_CONTINUE,      1, 1, JSTR_INTERNAL_IO_FTW_RECURSE, JSTR_INTERNAL_IO_FTW_RECURSE       },
		{ JSTR_IO_FTW_RET_SKIP_SUBTREE,  1, 0, JSTR_INTERNAL_IO_FTW_RECURSE, JSTR_INTERNAL_IO_FTW_NEXT          },
		{ JSTR_IO_FTW_RET_SKIP_SUBTREE,  1, 1, JSTR_INTERNAL_IO_FTW_NEXT,    JSTR_INTERNAL_IO_FTW_NEXT          },
		{ JSTR_IO_FTW_RET_SKIP_SIBLINGS, 1, 0, JSTR_INTERNAL_IO_FTW_RECURSE, JSTR_INTERNAL_IO_FTW_SKIP_SIBLINGS },
		{ JSTR_IO_FTW_RET_SKIP_SIBLINGS, 1, 1, JSTR_INTERNAL_IO_FTW_NEXT,    JSTR_INTERNAL_IO_FTW_NEXT          },
		{ JSTR_IO_FTW_RET_STOP,          1, 0, JSTR_INTERNAL_IO_FTW_NEXT,    JSTR_INTERNAL_IO_FTW_STOP          },
		{ JSTR_IO_FTW_RET_STOP,          1, 1, JSTR_INTERNAL_IO_FTW_RECURSE, JSTR_INTERNAL_IO_FTW_STOP          },
		{ 12345,                         1, 0, JSTR_INTERNAL_IO_FTW_RECURSE, JSTR_INTERNAL_IO_FTW_STOP          },
		{ 12345,                         1, 1, JSTR_INTERNAL_IO_FTW_NEXT,    JSTR_INTERNAL_IO_FTW_ERROR         }
	};
	size_t checked = 0;

	for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
		const struct map_case *const c = &cases[i];
		assert(jstr_internal_io_ftw_map_callback(c->ret, c->actionretval, c->at_root, c->on_continue) == c->expected);
		++checked;
	}

	assert(checked == sizeof cases / sizeof cases[0]);
	assert(jstr_internal_io_ftw_map_callback(0, 1, 0, JSTR_INTERNAL_IO_FTW_NEXT) == JSTR_INTERNAL_IO_FTW_STOP);
	return EXIT_SUCCESS;
}
