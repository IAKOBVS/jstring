/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

/*
 * Boundary and differential tests for SIMD string helpers that a libc
 * dispatch normally hides: stpcpy, strchrnul, strnchr, memrchr,
 * strncasechr, strcasechrnul, memcasechr, memmem.
 *
 * This lives in the impl group so the implementation is compiled into the
 * test translation unit (JSTR_IMPLEMENTATION). With JSTR_TEST defined (the
 * coverage "jstrtest" variant, and test.h in this TU) the public wrappers
 * prefer jstr's own SIMD/musl paths over libc, which is what makes these
 * helpers reachable at all. The same calls still exercise the configured
 * dispatch in the default variants, and every result is compared against a
 * libc-based reference, so the test is differential no matter which path is
 * selected.
 *
 * Oracles:
 *  - libc strchrnul/memrchr on Linux: glibc and musl provide them, only the
 *    declarations are hidden without _GNU_SOURCE (the suite builds with
 *    _XOPEN_SOURCE=700), so they are declared locally;
 *  - bounded libc memchr for strnchr (there is no libc strnchr);
 *  - libc stpcpy when the build detected it, otherwise its strlen+memcpy
 *    contract;
 *  - libc memmem on Linux for memmem; the scalar rigor_simd references cover
 *    the case-insensitive helpers and every function on other platforms.
 */

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "test.h"
#include "rigor.h"
#include "internal/simd/rigor_simd.h"

#if defined __linux__
extern char *strchrnul(const char *s, int c);
extern void *memrchr(const void *s, int c, size_t n);
extern void *memmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len);
#	define HAVE_LIBC_STRCHRNUL 1
#	define HAVE_LIBC_MEMRCHR   1
#	define HAVE_LIBC_MEMMEM    1
#else
#	define HAVE_LIBC_STRCHRNUL 0
#	define HAVE_LIBC_MEMRCHR   0
#	define HAVE_LIBC_MEMMEM    0
#endif

#define OFFSETS 64

static char *
ref_strchrnul(const char *s, int c)
{
#if HAVE_LIBC_STRCHRNUL
	return strchrnul(s, c);
#else
	return simd_ref_strchrnul(s, c);
#endif
}

static char *
ref_strnchr(const char *s, int c, size_t n)
{
	const char *const nul = (const char *)memchr(s, 0, n);
	const size_t lim = nul ? (size_t)(nul - s) : n;
	return (char *)memchr(s, c, lim);
}

static void *
ref_memrchr(const void *s, int c, size_t n)
{
#if HAVE_LIBC_MEMRCHR
	return memrchr(s, c, n);
#else
	return simd_ref_memrchr(s, c, n);
#endif
}

static char *
ref_stpcpy(char *dst, const char *src)
{
#if JSTR_HAVE_STPCPY
	return stpcpy(dst, src);
#else
	const size_t len = strlen(src);
	memcpy(dst, src, len + 1);
	return dst + len;
#endif
}

static void
check_strchrnul(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'z', 0x80, 0xFF };

	memset(storage, 0xA5, sizeof storage);

	/* Explicit boundaries. */
	{
		char empty[] = "";
		char one[] = "a";
		char three[] = "abc";
		char embedded[] = { 'a', 'b', 0, 'c', 0 };

		assert(jstr_strchrnul(empty, 'a') == empty);
		assert(jstr_strchrnul(empty, 0) == empty);
		assert(jstr_strchrnul(one, 'a') == one);
		assert(jstr_strchrnul(one, 'z') == one + 1);
		assert(jstr_strchrnul(three, 'a') == three); /* first allowed byte */
		assert(jstr_strchrnul(three, 'c') == three + 2); /* last byte before NUL */
		assert(jstr_strchrnul(three, 'z') == three + 3); /* no match: terminator */
		assert(jstr_strchrnul(three, 0) == three + 3);
		assert(jstr_strchrnul(embedded, 'c') == embedded + 2); /* NUL before match */
	}

	/* Differential: every boundary length, pattern, unaligned offset. */
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < OFFSETS; ++off) {
				unsigned char *const s = storage + 128 + off;
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
					const int c = chars[ci];
					char *const want = ref_strchrnul((const char *)s, c);
					char *const got = jstr_strchrnul((const char *)s, c);
					assert(got == want);
					assert(*want == '\0' || (unsigned char)*want == (unsigned char)c);
				}
			}
		}
	}
}

static void
check_strnchr(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'c', 'z', 0x80, 0xFF };

	memset(storage, 0xA5, sizeof storage);

	/* Explicit boundaries. */
	{
		char three[] = "abc";
		char embedded[] = { 'a', 'b', 0, 'c', 0 };

		assert(jstr_strnchr(three, 'a', 0) == NULL); /* n == 0 */
		assert(jstr_strnchr(three, 'a', 1) == three); /* first allowed byte */
		assert(jstr_strnchr(three, 'c', 2) == NULL); /* last allowed byte excluded */
		assert(jstr_strnchr(three, 'c', 3) == three + 2); /* last allowed byte */
		assert(jstr_strnchr(three, 'z', 3) == NULL); /* no match */
		assert(jstr_strnchr(three, 0, 3) == NULL); /* NUL is never reported */
		assert(jstr_strnchr(three, 'c', 99) == three + 2); /* n past the string */
		assert(jstr_strnchr(embedded, 'b', 4) == embedded + 1);
		assert(jstr_strnchr(embedded, 'c', 4) == NULL); /* NUL before n */
		assert(jstr_strnchr(embedded, 'c', 5) == NULL); /* still stops at NUL */
	}

	/* Differential: n at 0, inside, at and past each boundary length. */
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < OFFSETS; ++off) {
				unsigned char *const s = storage + 128 + off;
				const size_t ns[] = { 0, 1, len / 2, len, len + 1, 99 };
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
					for (size_t ni = 0; ni < sizeof ns / sizeof ns[0]; ++ni) {
						const int c = chars[ci];
						const size_t n = ns[ni];
						char *const want = ref_strnchr((const char *)s, c, n);
						char *const got = jstr_strnchr((const char *)s, c, n);
						assert(got == want);
						assert(want == NULL || (unsigned char)*want == (unsigned char)c);
					}
				}
			}
		}
	}
}

static void
check_memrchr(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'z', 0x80, 0xFF };

	memset(storage, 0xA5, sizeof storage);

	/* Explicit boundaries, including embedded NULs (binary-safe). */
	{
		unsigned char bin[] = { 'x', 0, 'y', 'x', 0, 'z' };

		assert(jstr_memrchr(bin, 'x', 0) == NULL); /* n == 0 */
		assert(jstr_memrchr(bin, 'x', 1) == bin); /* first byte */
		assert(jstr_memrchr(bin, 'x', 3) == bin); /* later occurrence excluded */
		assert(jstr_memrchr(bin, 'x', 4) == bin + 3); /* last occurrence */
		assert(jstr_memrchr(bin, 'z', 6) == bin + 5); /* last allowed byte */
		assert(jstr_memrchr(bin, 'z', 5) == NULL); /* last byte excluded */
		assert(jstr_memrchr(bin, 'q', 6) == NULL); /* no match */
		assert(jstr_memrchr(bin, 0, 2) == bin + 1); /* embedded NUL */
		assert(jstr_memrchr(bin, 0, 5) == bin + 4); /* last NUL */
	}

	/* Differential: n at 0, inside, at and past each boundary length. */
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < OFFSETS; ++off) {
				unsigned char *const s = storage + 128 + off;
				const size_t ns[] = { 0, 1, len ? len - 1 : 0, len, len + 1 };
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
					for (size_t ni = 0; ni < sizeof ns / sizeof ns[0]; ++ni) {
						const int c = chars[ci];
						const size_t n = ns[ni];
						void *const want = ref_memrchr(s, c, n);
						void *const got = jstr_memrchr(s, c, n);
						assert(got == want);
						assert(want == NULL || *(unsigned char *)want == (unsigned char)c);
					}
				}
			}
		}
	}
}

static void
check_stpcpy(void)
{
	unsigned char src[2064], dst[2064];
	static const size_t dst_offsets[] = { 0, 1, 7, 8, 15, 16, 17, 31, 32, 33, 47, 48, 63 };

	memset(src, 0xA5, sizeof src);

	/* Explicit boundaries. */
	{
		char buf[16];

		memset(buf, 0x5A, sizeof buf);
		assert(jstr_stpcpy(buf, "") == buf);
		assert(buf[0] == '\0');
		assert(buf[1] == 0x5A);

		memset(buf, 0x5A, sizeof buf);
		assert(jstr_stpcpy(buf, "abc") == buf + 3);
		assert(memcmp(buf, "abc\0", 4) == 0);
		assert(buf[4] == 0x5A);
	}

	/* Differential: source and destination both unaligned. */
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t soff = 0; soff < OFFSETS; ++soff) {
				unsigned char *const s = src + 128 + soff;
				size_t slen;
				simd_fill(s, len, pat);
				slen = strlen((const char *)s);
				for (size_t di = 0; di < sizeof dst_offsets / sizeof dst_offsets[0]; ++di) {
					unsigned char *const d = dst + 128 + dst_offsets[di];
					memset(dst, 0xA5, sizeof dst);
					char *const want = ref_stpcpy((char *)d, (const char *)s);
					assert(want == (char *)d + slen);
					assert(jstr_stpcpy((char *)d, (const char *)s) == want);
					assert(memcmp(d, s, slen + 1) == 0);
					assert(d[-1] == 0xA5);
					assert(d[slen + 1] == 0xA5);
				}
			}
		}
	}
}

static void
check_strncasechr(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'B', 'c', 'z', 0x80, 0xFF };

	memset(storage, 0xA5, sizeof storage);

	/* Explicit boundaries. */
	{
		char three[] = "aBc";
		char embedded[] = { 'a', 'b', 0, 'c', 0 };

		assert(jstr_strncasechr(three, 'a', 0) == NULL); /* n == 0 */
		assert(jstr_strncasechr(three, 'A', 1) == three); /* first allowed byte */
		assert(jstr_strncasechr(three, 'C', 2) == NULL); /* last allowed byte excluded */
		assert(jstr_strncasechr(three, 'C', 3) == three + 2); /* last allowed byte */
		assert(jstr_strncasechr(three, 'z', 3) == NULL); /* no match */
		assert(jstr_strncasechr(three, 0, 3) == NULL); /* NUL is never reported */
		assert(jstr_strncasechr(embedded, 'b', 4) == embedded + 1);
		assert(jstr_strncasechr(embedded, 'C', 4) == NULL); /* NUL before n */
		assert(jstr_strncasechr(embedded, 'C', 5) == NULL); /* still stops at NUL */
	}

	/* Differential: n at 0, inside, at and past each boundary length. */
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < OFFSETS; ++off) {
				unsigned char *const s = storage + 128 + off;
				const size_t ns[] = { 0, 1, len / 2, len, len + 1, 99 };
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
					for (size_t ni = 0; ni < sizeof ns / sizeof ns[0]; ++ni) {
						const int c = chars[ci];
						const size_t n = ns[ni];
						char *const want = simd_ref_strncasechr((const char *)s, c, n);
						char *const got = jstr_strncasechr((const char *)s, c, n);
						assert(got == want);
						assert(want == NULL
						       || simd_lower((unsigned char)*want) == simd_lower((unsigned char)c));
					}
				}
			}
		}
	}
}

static void
check_strcasechrnul(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'B', 'c', 'z', 0x80, 0xFF };

	memset(storage, 0xA5, sizeof storage);

	/* Explicit boundaries. */
	{
		char empty[] = "";
		char three[] = "aBc";
		char embedded[] = { 'a', 'b', 0, 'c', 0 };

		assert(jstr_strcasechrnul(empty, 'a') == empty);
		assert(jstr_strcasechrnul(empty, 0) == empty);
		assert(jstr_strcasechrnul(three, 'A') == three); /* first allowed byte */
		assert(jstr_strcasechrnul(three, 'C') == three + 2); /* last byte before NUL */
		assert(jstr_strcasechrnul(three, 'z') == three + 3); /* no match: terminator */
		assert(jstr_strcasechrnul(three, 0) == three + 3);
		assert(jstr_strcasechrnul(embedded, 'C') == embedded + 2); /* NUL before match */
	}

	/* Differential: every boundary length, pattern, unaligned offset. */
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < OFFSETS; ++off) {
				unsigned char *const s = storage + 128 + off;
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
					const int c = chars[ci];
					char *const want = simd_ref_strcasechrnul((const char *)s, c);
					char *const got = jstr_strcasechrnul((const char *)s, c);
					assert(got == want);
					assert(*want == '\0'
					       || simd_lower((unsigned char)*want) == simd_lower((unsigned char)c));
				}
			}
		}
	}
}

static void
check_memcasechr(void)
{
	unsigned char storage[2064];
	static const int chars[] = { 0, 'a', 'A', 'b', 'B', 'z', 0x80, 0xFF };

	memset(storage, 0xA5, sizeof storage);

	/* Explicit boundaries, including embedded NULs (binary-safe). */
	{
		unsigned char bin[] = { 'x', 0, 'Y', 'x', 0, 'z' };

		assert(jstr_memcasechr(bin, 'X', 0) == NULL); /* n == 0 */
		assert(jstr_memcasechr(bin, 'X', 1) == bin); /* first byte */
		assert(jstr_memcasechr(bin, 'y', 2) == NULL); /* last byte excluded */
		assert(jstr_memcasechr(bin, 'y', 3) == bin + 2); /* last allowed byte */
		assert(jstr_memcasechr(bin, 0, 2) == bin + 1); /* embedded NUL */
		assert(jstr_memcasechr(bin, 'z', 5) == NULL);
		assert(jstr_memcasechr(bin, 'Z', 6) == bin + 5);
		assert(jstr_memcasechr(bin, 'q', 6) == NULL); /* no match */
	}

	/* Differential: n at 0, inside, at and past each boundary length. */
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (!JSTR_TEST_SLOW && len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t off = 0; off < OFFSETS; ++off) {
				unsigned char *const s = storage + 128 + off;
				const size_t ns[] = { 0, 1, len / 2, len, len + 1 };
				simd_fill(s, len, pat);
				for (size_t ci = 0; ci < sizeof chars / sizeof chars[0]; ++ci) {
					for (size_t ni = 0; ni < sizeof ns / sizeof ns[0]; ++ni) {
						const int c = chars[ci];
						const size_t n = ns[ni];
						void *const want = simd_ref_memcasechr(s, c, n);
						void *const got = jstr_memcasechr(s, c, n);
						assert(got == want);
						assert(want == NULL
						       || simd_lower(*(unsigned char *)want) == simd_lower((unsigned char)c));
					}
				}
			}
		}
	}
}

static void *
ref_memmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len)
{
#if HAVE_LIBC_MEMMEM
	return memmem(hs, hs_len, ne, ne_len);
#else
	return simd_ref_memmem(hs, hs_len, ne, ne_len);
#endif
}

static void
check_memmem(void)
{
	unsigned char storage[2064];
	/* 14 offsets spanning every alignment class of 16, 32 and 64-byte vectors. */
	static const size_t offsets[] = { 0, 1, 3, 7, 8, 15, 16, 17, 31, 32, 33, 47, 48, 63 };

	memset(storage, 0xA5, sizeof storage);

	/* Explicit boundaries. */
	{
		char hay[] = "abcabc";
		unsigned char bin[] = { 'a', 0, 'b', 'a', 0, 'b' };

		assert(jstr_memmem(hay, 6, "", 0) == hay); /* empty needle */
		assert(jstr_memmem(hay, 0, "", 0) == hay);
		assert(jstr_memmem(hay, 6, "a", 1) == hay); /* match at first byte */
		assert(jstr_memmem(hay, 6, "c", 1) == hay + 2);
		assert(jstr_memmem(hay, 6, "abc", 3) == hay);
		assert(jstr_memmem(hay, 6, "cab", 3) == hay + 2);
		assert(jstr_memmem(hay, 6, "bc", 2) == hay + 1);
		assert(jstr_memmem(hay, 6, "abcabc", 6) == hay); /* last possible start */
		assert(jstr_memmem(hay, 6, "abcabcd", 7) == NULL); /* needle longer */
		assert(jstr_memmem(hay, 6, "xyz", 3) == NULL); /* no match */
		assert(jstr_memmem(bin, 6, "\0b", 2) == bin + 1); /* binary data */
		assert(jstr_memmem(bin, 6, "ab", 2) == NULL); /* NUL splits "ab" */
	}

	/* Differential: haystack 0..128 bytes, needle at the first, middle and
	 * last possible position plus an over-long needle. Longer haystacks are
	 * skipped in every variant; 128 already covers 16/32/64-byte vectors. */
	for (size_t li = 0; li < RIGOR_NLENS; ++li) {
		const size_t len = rigor_lens[li];
		if (len > 128)
			continue;
		for (int pat = 0; pat < 4; ++pat) {
			for (size_t oi = 0; oi < sizeof offsets / sizeof offsets[0]; ++oi) {
				unsigned char *const s = storage + 128 + offsets[oi];
				size_t ms[10];
				size_t nm = 0;
				simd_fill(s, len, pat);
				ms[nm++] = 0;
				ms[nm++] = 1;
				if (len >= 2)
					ms[nm++] = 2;
				if (len >= 3)
					ms[nm++] = 3;
				if (len >= 8)
					ms[nm++] = 8;
				if (len >= 16)
					ms[nm++] = 16;
				if (len >= 32)
					ms[nm++] = 32;
				ms[nm++] = len / 2;
				ms[nm++] = len;
				ms[nm++] = len + 1;
				for (size_t mi = 0; mi < nm; ++mi) {
					const size_t m = ms[mi];
					for (size_t pi = 0; pi < 3; ++pi) {
						const size_t pos = pi == 0 ? 0 : (pi == 1 ? len / 2 : (m <= len ? len - m : 0));
						const unsigned char *const ne = s + pos;
						void *const want = ref_memmem(s, len, ne, m);
						void *const got = jstr_memmem(s, len, ne, m);
						assert(got == want);
						assert(simd_ref_memmem(s, len, ne, m) == want);
						if (m == 0)
							assert(got == s);
						if (m > len)
							assert(got == NULL);
						if (got != NULL) {
							const unsigned char *const g = got;
							assert(g >= s && g + m <= s + len);
							assert(m == 0 || memcmp(g, ne, m) == 0);
						}
					}
				}
			}
		}
	}
}

int
main(void)
{
	check_strchrnul();
	check_strnchr();
	check_memrchr();
	check_stpcpy();
	check_strncasechr();
	check_strcasechrnul();
	check_memcasechr();
	check_memmem();
	return EXIT_SUCCESS;
}
