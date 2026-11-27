/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	char got[192], want[192];
	static const int bytes[] = {0x00, 0x41, 0xFF};

	for (size_t bi = 0; bi < sizeof bytes / sizeof bytes[0]; ++bi) {
		for (size_t off = 0; off < 16; ++off) {
			for (size_t len = 0; len <= 128; ++len) {
				memset(got, 0xA5, sizeof got);
				memset(want, 0xA5, sizeof want);
				memset(got + off, 'x', len);
				memset(want + off, 'x', len);
				got[off + len] = '\0';
				want[off + len] = '\0';
				char *const r = jstr_stpset(got + off, bytes[bi]);
				memset(want + off, bytes[bi], len);
				assert(r == got + off + len);
				assert(*r == '\0');
				assert(!memcmp(got, want, sizeof got));
			}
		}
	}

	char empty[] = "";
	assert(jstr_stpset(empty, 0xFF) == empty);
	assert(empty[0] == '\0');
	return EXIT_SUCCESS;
}
