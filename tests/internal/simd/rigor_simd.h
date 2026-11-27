/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#ifndef JSTR_TEST_SIMD_RIGOR_H
#define JSTR_TEST_SIMD_RIGOR_H

#include <stddef.h>
#include <string.h>

static inline unsigned char
simd_lower(unsigned char c)
{
	return (c >= 'A' && c <= 'Z') ? (unsigned char)(c + ('a' - 'A')) : c;
}

static inline unsigned char
simd_upper(unsigned char c)
{
	return (c >= 'a' && c <= 'z') ? (unsigned char)(c - ('a' - 'A')) : c;
}

static inline void
simd_fill(unsigned char *p, size_t n, int pat)
{
	static const unsigned char bytes[] = {
		0, 'a', 'A', 'b', 'B', 'z', 'Z', '0', '~', 0x7F, 0x80, 0xFF
	};
	for (size_t i = 0; i < n; ++i) {
		if (pat == 0)
			p[i] = bytes[i % sizeof bytes];
		else if (pat == 1)
			p[i] = (unsigned char)('a' + ((i * 7 + 1) % 26));
		else if (pat == 2)
			p[i] = (i % 13 == 0) ? 0 : (unsigned char)('A' + (i % 26));
		else
			p[i] = (unsigned char)((i * 31 + pat) & 0xFF);
	}
	p[n] = '\0';
}

static inline size_t
simd_ref_countchr(const char *s, int c)
{
	size_t n = 0;
	for (; *s; ++s)
		if ((unsigned char)*s == (unsigned char)c)
			++n;
	return n;
}

static inline size_t
simd_ref_countchr_len(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	size_t count = 0;
	for (size_t i = 0; i < n; ++i)
		if (p[i] == (unsigned char)c)
			++count;
	return count;
}

static inline char *
simd_ref_strchrnul(const char *s, int c)
{
	while (*s && (unsigned char)*s != (unsigned char)c)
		++s;
	return (char *)s;
}

static inline char *
simd_ref_strchr(const char *s, int c)
{
	char *const p = simd_ref_strchrnul(s, c);
	return *p ? p : NULL;
}

static inline char *
simd_ref_strcasechrnul(const char *s, int c)
{
	const unsigned char lo = simd_lower((unsigned char)c);
	const unsigned char *p = (const unsigned char *)s;
	while (*p && simd_lower(*p) != lo)
		++p;
	return (char *)p;
}

static inline char *
simd_ref_strcasechr(const char *s, int c)
{
	char *const p = simd_ref_strcasechrnul(s, c);
	return *p == (char)c ? p : NULL;
}

static inline char *
simd_ref_strnchr(const char *s, int c, size_t n)
{
	for (size_t i = 0; i < n && s[i]; ++i)
		if ((unsigned char)s[i] == (unsigned char)c)
			return (char *)(s + i);
	return NULL;
}

static inline char *
simd_ref_strncasechr(const char *s, int c, size_t n)
{
	const unsigned char lo = simd_lower((unsigned char)c);
	for (size_t i = 0; i < n && s[i]; ++i)
		if (simd_lower((unsigned char)s[i]) == lo)
			return (char *)(s + i);
	return NULL;
}

static inline void *
simd_ref_memcasechr(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char lo = simd_lower((unsigned char)c);
	for (size_t i = 0; i < n; ++i)
		if (simd_lower(p[i]) == lo)
			return (void *)(p + i);
	return NULL;
}

static inline void *
simd_ref_memrchr(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	while (n)
		if (p[--n] == (unsigned char)c)
			return (void *)(p + n);
	return NULL;
}

static inline void *
simd_ref_memmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len)
{
	const unsigned char *h = (const unsigned char *)hs;
	const unsigned char *n = (const unsigned char *)ne;
	if (!ne_len)
		return (void *)h;
	if (ne_len > hs_len)
		return NULL;
	for (size_t i = 0; i + ne_len <= hs_len; ++i)
		if (!memcmp(h + i, n, ne_len))
			return (void *)(h + i);
	return NULL;
}

static inline char *
simd_ref_stpcpy(char *dst, const char *src)
{
	while ((*dst++ = *src++)) {}
	return dst - 1;
}

#endif
