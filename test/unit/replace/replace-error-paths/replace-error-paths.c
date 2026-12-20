/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/* Overflow and allocation-failure returns in replace.h. The failing calls
 * stop before the buffers are read or written, so the sizes can be far beyond
 * the real allocations. */

#define _XOPEN_SOURCE 700

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <unistd.h>

#include "jstr.h"
#include "replace.h"

/* Let the sanitizer allocator return NULL for deliberately impossible
 * allocations so the library error paths are observed instead of an abort. */
const char *
__asan_default_options(void)
{
	return "allocator_may_return_null=1";
}

const char *
__tsan_default_options(void)
{
	return "allocator_may_return_null=1";
}

int
main(void)
{
	char *s = NULL;
	size_t sz = 0, cap = 0;

	/* insert_len: reserve failure. */
	s = malloc(8);
	assert(s);
	strcpy(s, "abc");
	sz = SIZE_MAX / 2;
	cap = 0;
	assert(jstr_insert_len(&s, &sz, &cap, 0, "x", 1) == JSTR_RET_ERR);

	/* rplcat_len: new length overflow. */
	strcpy(s, "abcd");
	sz = 4;
	cap = 8;
	assert(jstr_rplcat_len(&s, &sz, &cap, 0, "x", SIZE_MAX - 4, 0) == NULL);
	/* rplcat_len: reserve failure. */
	sz = 0;
	cap = 0;
	assert(jstr_rplcat_len(&s, &sz, &cap, 0, "x", SIZE_MAX / 2, 0) == NULL);

	/* place_len: new_len + 1 overflow. */
	sz = 3;
	cap = 8;
	assert(jstr_place_len(&s, &sz, &cap, SIZE_MAX - 1, "x", 1) == JSTR_RET_ERR);
	/* place_len: reserve failure. */
	sz = 3;
	cap = 8;
	assert(jstr_place_len(&s, &sz, &cap, 0, "x", SIZE_MAX / 2) == JSTR_RET_ERR);

	/* repeat_len: size overflow. */
	sz = SIZE_MAX / 2 + 1;
	cap = 8;
	assert(jstr_repeat_len(&s, &sz, &cap, 2) == JSTR_RET_ERR);
	/* repeat_len: reserve failure. */
	sz = SIZE_MAX / 4;
	cap = 0;
	assert(jstr_repeat_len(&s, &sz, &cap, 2) == JSTR_RET_ERR);

	/* insertafterallchr_len: new_sz + 1 overflow (sum is exactly SIZE_MAX
	 * so the earlier addition check passes). */
	strcpy(s, "a");
	sz = 1;
	cap = 8;
	assert(jstr_insertafterallchr_len(&s, &sz, &cap, 'a', "x", SIZE_MAX - 1) == JSTR_RET_ERR);
	/* insertafterallchr_len: reserve failure. */
	sz = 1;
	cap = 8;
	assert(jstr_insertafterallchr_len(&s, &sz, &cap, 'a', "x", (size_t)1 << 40) == JSTR_RET_ERR);

	/* insertafterall_len: new_sz + 1 overflow. */
	strcpy(s, "xaby");
	sz = 4;
	cap = 8;
	assert(jstr_insertafterall_len(&s, &sz, &cap, "ab", 2, "x", SIZE_MAX - 4) == JSTR_RET_ERR);
	/* insertafterall_len: reserve failure. */
	sz = 4;
	cap = 8;
	assert(jstr_insertafterall_len(&s, &sz, &cap, "ab", 2, "x", (size_t)1 << 40) == JSTR_RET_ERR);

	/* rplclast_len: reserve failure. */
	strcpy(s, "abcabc");
	sz = 6;
	cap = 8;
	assert(jstr_rplclast_len(&s, &sz, &cap, "abc", 3, "x", (size_t)1 << 40) == -1);

	/* rplc_len_from_exec: reserve failure. */
	{
		jstr_twoway_ty t;
		jstr_memmem_comp(&t, "b", 1);
		strcpy(s, "abc");
		sz = 3;
		cap = 8;
		assert(jstr_rplc_len_from_exec(&t, &s, &sz, &cap, 0, "b", 1, "x", (size_t)1 << 40) == -1);
	}

	/* rplcn_len_from_exec: single-match reserve failure (n > 1 so the
	 * n == 1 delegation to rplc_len_from_exec is skipped). */
	{
		jstr_twoway_ty t;
		jstr_memmem_comp(&t, "a", 1);
		strcpy(s, "xax");
		sz = 3;
		cap = 8;
		assert(jstr_rplcn_len_from_exec(&t, &s, &sz, &cap, 0, "a", 1, "x", (size_t)1 << 40, 2) == (size_t)-1);
	}

	free(s);
	s = malloc(128);
	assert(s);


	/* rplcn_len_from_exec: new_size + first_len overflow. */
	{
		jstr_twoway_ty t;
		const size_t delta = (SIZE_MAX - 150) / 2;
		memset(s, 'a', 99);
		s[99] = '\0';
		sz = 99;
		cap = 128;
		jstr_memmem_comp(&t, "a", 1);
		assert(jstr_rplcn_len_from_exec(&t, &s, &sz, &cap, 0, "a", 1, "x", delta + 1, 2) == (size_t)-1);
	}

	/* rplcn_len_from_exec: reserve failure after the count pass. */
	{
		jstr_twoway_ty t;
		memset(s, 'a', 99);
		s[99] = '\0';
		sz = 99;
		cap = 128;
		jstr_memmem_comp(&t, "a", 1);
		assert(jstr_rplcn_len_from_exec(&t, &s, &sz, &cap, 0, "a", 1, "x", (size_t)1 << 40, 2) == (size_t)-1);
	}

#if !defined(__SANITIZE_ADDRESS__) && !defined(__SANITIZE_THREAD__)
	/* insertafterall_len: offset-array malloc failure after a successful
	 * reserve (src_len == 0 leaves the buffer length unchanged). */
	{
		struct rlimit old, lim;
		FILE *statm = fopen("/proc/self/statm", "r");
		unsigned long pages = 0, res = 0;
		assert(statm);
		assert(fscanf(statm, "%lu %lu", &pages, &res) == 2);
		fclose(statm);
		char *big = malloc(1u << 20);
		assert(big);
		for (size_t i = 0; i + 1 < (1u << 20); i += 2) {
			big[i] = 'a';
			big[i + 1] = 'b';
		}
		free(s);
		assert(getrlimit(RLIMIT_AS, &old) == 0);
		lim = old;
		lim.rlim_cur = pages * (unsigned long)sysconf(_SC_PAGESIZE) + (1u << 20);
		if (old.rlim_cur == RLIM_INFINITY || lim.rlim_cur < old.rlim_cur)
			assert(setrlimit(RLIMIT_AS, &lim) == 0);
		s = big;
		sz = (1u << 20);
		cap = sz + 1;
		assert(jstr_insertafterall_len(&s, &sz, &cap, "ab", 2, "x", 0) == JSTR_RET_ERR);
		assert(setrlimit(RLIMIT_AS, &old) == 0);
		free(big);
		s = NULL;
		sz = 0;
		cap = 0;
	}
#endif

	free(s);
	return EXIT_SUCCESS;
}
