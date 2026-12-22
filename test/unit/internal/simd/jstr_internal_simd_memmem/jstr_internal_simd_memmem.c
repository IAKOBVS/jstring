/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "test.h"
#include "rigor.h"
#include "internal/simd.h"
#include "internal/simd/rigor_simd.h"

#ifdef JSTR_HAVENT_MEMMEM_SIMD
#define MEMMEM jstr_memmem
#else
#define MEMMEM jstr_internal_simd_memmem
#endif

int
main(void)
{
	unsigned char hs[2064], ne[80];
	static const size_t needle_lens[] = { 0, 1, 2, 3, 7, 16, 32 };

	assert(MEMMEM("hello world", 11, "world", 5) == (void *)("hello world" + 6));
	assert(MEMMEM("hello", 5, "", 0) == (void *)"hello");

	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t hl = rigor_lens[li];
		if (!JSTR_TEST_SLOW && hl > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			simd_fill(hs, hl, pat);
			for (size_t ni = 0; ni < sizeof(needle_lens) / sizeof(needle_lens[0]); ++ni) {
				const size_t nl = needle_lens[ni];
				simd_fill(ne, nl, pat + 1);
				if (nl && nl <= hl)
					memcpy(ne, hs + (hl - nl) / 2, nl);
				void *const want = simd_ref_memmem(hs, hl, ne, nl);
				void *const got = MEMMEM(hs, hl, ne, nl);
				assert(got == want);
				assert(got == NULL || (size_t)((unsigned char *)got - hs) + nl <= hl);
			}
		}
	}

#ifndef JSTR_HAVENT_MEMMEM_SIMD
	/* A page-crossing needle longer than one vector: the memcpy fallback
	 * must not copy more than VEC_SIZE bytes into the stack vector. */
	{
		const long page = sysconf(_SC_PAGESIZE);
		assert(page > 0);
		const size_t nl = VEC_SIZE * 8;
		unsigned char *const map = mmap(NULL, (size_t)page * 2, PROT_READ | PROT_WRITE,
		                                MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
		assert(map != MAP_FAILED);
		unsigned char *const ne_p = map + (size_t)page - 1;
		memset(ne_p, 'a', nl);
		unsigned char *const hs_p = malloc(nl + VEC_SIZE);
		assert(hs_p != NULL);
		memset(hs_p, 'a', nl + VEC_SIZE);
		void *const got = jstr_internal_simd_memmem(hs_p, nl + VEC_SIZE, ne_p, nl);
		assert(got == NULL || ((unsigned char *)got >= hs_p && (size_t)((unsigned char *)got - hs_p) + nl <= nl + VEC_SIZE));
		free(hs_p);
		munmap(map, (size_t)page * 2);
	}
#endif
	return EXIT_SUCCESS;
}
