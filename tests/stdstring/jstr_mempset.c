/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	unsigned char got[192], want[192];
	static const int bytes[] = {0x00, 0x41, 0xFF};

	for (size_t bi = 0; bi < sizeof bytes / sizeof bytes[0]; ++bi) {
		for (size_t off = 0; off < 16; ++off) {
			for (size_t n = 0; n <= 128; ++n) {
				memset(got, 0xA5, sizeof got);
				memset(want, 0xA5, sizeof want);
				void *const r = jstr_mempset(got + off, bytes[bi], n);
				memset(want + off, bytes[bi], n);
				assert(r == got + off + n);
				assert(!memcmp(got, want, sizeof got));
			}
		}
	}

	assert(jstr_mempset(got, 0xFF, 0) == got);
	return EXIT_SUCCESS;
}
