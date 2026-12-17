/* SPDX-License-Identifier: MIT */
/* Cross-checks related search entry points against each other and against
 * naive references over binary data at SIMD boundary lengths:
 *   memmem / memmemnul / memnmem / strstr_len
 *   memrmem / strrstr_len
 */

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "rigor.h"

static void *
ref_memmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len)
{
	const unsigned char *h = (const unsigned char *)hs;
	const unsigned char *n = (const unsigned char *)ne;
	if (ne_len == 0)
		return (void *)h;
	if (hs_len < ne_len)
		return NULL;
	for (size_t i = 0; i + ne_len <= hs_len; ++i)
		if (h[i] == n[0] && memcmp(h + i, n, ne_len) == 0)
			return (void *)(h + i);
	return NULL;
}

static void *
ref_memrmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len)
{
	const unsigned char *h = (const unsigned char *)hs;
	const unsigned char *n = (const unsigned char *)ne;
	if (ne_len == 0)
		return (void *)(h + hs_len);
	if (hs_len < ne_len)
		return NULL;
	for (size_t i = hs_len - ne_len + 1; i-- > 0;)
		if (memcmp(h + i, n, ne_len) == 0)
			return (void *)(h + i);
	return NULL;
}

int
main(void)
{
	unsigned char hs[1025 + 1];
	unsigned char ne[1025 + 1];

	/* Empty-needle contract differs between the forward and reverse APIs. */
	assert(jstr_memmem("abc", 3, "", 0) == (void *)"abc");
	assert(jstr_memrmem("abc", 3, "", 0) == (void *)"abc" + 3);
	assert(jstr_memmemnul("abc", 3, "", 0) == (void *)"abc");

	rigor_srand(0x51e2c0de);
	for (size_t hi = 0; hi < RIGOR_NLENS; ++hi) {
		const size_t hl = rigor_lens[hi];
		rigor_fill(hs, hl, 1);
		for (size_t ni = 0; ni < RIGOR_NLENS; ++ni) {
			const size_t nl = rigor_lens[ni];
			if (nl && nl <= hl) {
				const size_t at = (hi * 3 + ni * 17) % (hl - nl + 1);
				memcpy(ne, hs + at, nl);
			} else {
				rigor_fill(ne, nl, 1);
			}

			void *const m = jstr_memmem(hs, hl, ne, nl);
			void *const rm = jstr_memrmem(hs, hl, ne, nl);

			RCHECK(m == ref_memmem(hs, hl, ne, nl));
			RCHECK(rm == ref_memrmem(hs, hl, ne, nl));

			/* memmemnul never returns NULL. */
			RCHECK(jstr_memmemnul(hs, hl, ne, nl) == (m ? m : hs + hl));

			/* char* wrappers are thin aliases of the _mem forms. */
			RCHECK(jstr_strstr_len((const char *)hs, hl, (const char *)ne, nl) == (char *)m);
			RCHECK(jstr_strrstr_len((const char *)hs, hl, (const char *)ne, nl) == (char *)rm);

			/* memnmem is memmem over the first min(hs_len, n) bytes. */
			const size_t bound = (hi * 19 + ni * 23) % (hl + 1);
			RCHECK(jstr_memnmem(hs, hl, ne, nl, bound) == jstr_memmem(hs, bound, ne, nl));

			/* A forward hit implies a reverse hit no earlier than it. */
			if (m)
				RCHECK(rm && (unsigned char *)rm >= (unsigned char *)m);
		}
	}
	return 0;
}
