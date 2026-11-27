/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "jstr.h"

int
main(void)
{
	unsigned char buf[192];
	static const int bytes[] = {0x00, 0x41, 0xFF};
	static const size_t szs[] = {0, 1, 7, 64, sizeof buf};
	static const size_t ns[] = {0, 1, 8, 65, 4096};

	for (size_t off = 0; off < 16; ++off) {
		for (size_t i = 0; i < sizeof buf - off; ++i)
			buf[off + i] = (unsigned char)(i * 31 + off);
		buf[off] = 0;
		buf[off + 3] = 0xFF;
		buf[off + 9] = 0x41;

		for (size_t si = 0; si < sizeof szs / sizeof szs[0]; ++si) {
			const size_t sz = szs[si];
			if (sz > sizeof buf - off)
				continue;
			for (size_t ni = 0; ni < sizeof ns / sizeof ns[0]; ++ni) {
				for (size_t bi = 0; bi < sizeof bytes / sizeof bytes[0]; ++bi) {
					const size_t search = sz < ns[ni] ? sz : ns[ni];
					void *const got = jstr_memnchr(buf + off, bytes[bi], sz, ns[ni]);
					void *const want = memchr(buf + off, bytes[bi], search);
					assert(got == want);
					if (got)
						assert((unsigned char *)got >= buf + off && (unsigned char *)got < buf + off + search);
				}
			}
		}
	}

	assert(jstr_memnchr(buf, 0x41, 0, 10) == NULL);
	return EXIT_SUCCESS;
}
