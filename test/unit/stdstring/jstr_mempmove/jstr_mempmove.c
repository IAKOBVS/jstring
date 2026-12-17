/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

#define MOVE_BUFSZ 192

static void
check_move(size_t dst_off, size_t src_off, size_t n)
{
	unsigned char got[MOVE_BUFSZ], want[MOVE_BUFSZ];

	for (size_t i = 0; i < sizeof got; ++i) {
		got[i] = (unsigned char)(i * 17 + 3);
		want[i] = got[i];
	}
	void *const r = jstr_mempmove(got + dst_off, got + src_off, n);
	memmove(want + dst_off, want + src_off, n);
	assert(r == got + dst_off + n);
	assert(!memcmp(got, want, sizeof got));
}

int
main(void)
{
	for (size_t dst = 0; dst < 16; ++dst) {
		for (size_t src = 0; src < 16; ++src) {
			for (size_t n = 0; n <= 128; ++n) {
				if (dst + n > MOVE_BUFSZ || src + n > MOVE_BUFSZ)
					continue;
				check_move(dst, src, n);
			}
		}
	}

	check_move(1, 0, 64);
	check_move(0, 1, 64);
	check_move(64, 63, 128);
	check_move(63, 64, 128);
	return EXIT_SUCCESS;
}
