/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#ifndef JSTR_TEST_MUSL_RIGOR_H
#define JSTR_TEST_MUSL_RIGOR_H

#include <stddef.h>
#include <string.h>

static const size_t musl_lens[] = { 0, 1, 2, 15, 16, 17, 31, 32, 33, 64, 65 };
#define MUSL_NLENS (sizeof(musl_lens) / sizeof(musl_lens[0]))

static const unsigned char musl_bytes[] = {
	0, 'a', 'A', 'b', 'B', 'z', 'Z', '0', '~', 0x7F, 0x80, 0xFF
};

static void
musl_fill(unsigned char *p, size_t n, unsigned pat)
{
	for (size_t i = 0; i < n; ++i) {
		if (pat == 0)
			p[i] = musl_bytes[i % sizeof musl_bytes];
		else if (pat == 1)
			p[i] = (unsigned char)('a' + ((i * 7 + pat) % 26));
		else if (pat == 2)
			p[i] = (i % 17 == 0) ? 0 : (unsigned char)('A' + (i % 26));
		else
			p[i] = (unsigned char)((i * 31 + pat) & 0xFF);
	}
}

static unsigned char
musl_lower(unsigned char b)
{
	return (b >= 'A' && b <= 'Z') ? (unsigned char)(b + ('a' - 'A')) : b;
}

static int
musl_in_set(const char *set, unsigned char b)
{
	if (!set[0])
		return 0;
	if (!set[1])
		return b == (unsigned char)set[0];
	for (; *set; ++set)
		if (b == (unsigned char)*set)
			return 1;
	return 0;
}

static void *
musl_ref_memrchr(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	while (n)
		if (p[--n] == (unsigned char)c)
			return (void *)(p + n);
	return NULL;
}

static char *
musl_ref_strcasechrnul(const char *s, int c)
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char lc = musl_lower((unsigned char)c);
	while (*p && musl_lower(*p) != lc)
		++p;
	return (char *)p;
}

static void *
musl_ref_memcasechr(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char lc = musl_lower((unsigned char)c);
	for (size_t i = 0; i < n; ++i)
		if (musl_lower(p[i]) == lc)
			return (void *)(p + i);
	return NULL;
}

static char *
musl_ref_strnchr(const char *s, int c, size_t n)
{
	for (size_t i = 0; i < n && s[i]; ++i)
		if ((unsigned char)s[i] == (unsigned char)c)
			return (char *)(s + i);
	return NULL;
}

static char *
musl_ref_strncasechr(const char *s, int c, size_t n)
{
	const unsigned char lc = musl_lower((unsigned char)c);
	for (size_t i = 0; i < n && s[i]; ++i)
		if (musl_lower((unsigned char)s[i]) == lc)
			return (char *)(s + i);
	return NULL;
}

static size_t
musl_ref_memspn(const void *s, const char *set, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	size_t i = 0;
	while (i < n && musl_in_set(set, p[i]))
		++i;
	return i;
}

static size_t
musl_ref_memcspn(const void *s, const char *set, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	size_t i = 0;
	while (i < n && !musl_in_set(set, p[i]))
		++i;
	return i;
}

static size_t
musl_ref_memrspn(const void *s, const char *set, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	if (!set[0] || !n)
		return 0;
	size_t i = n;
	while (i && musl_in_set(set, p[i - 1]))
		--i;
	return i;
}

static size_t
musl_ref_memrcspn(const void *s, const char *set, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;
	if (!set[0])
		return n;
	if (!n)
		return 0;
	for (size_t i = n; i; --i)
		if (musl_in_set(set, p[i - 1]))
			return i;
	return 0;
}

#endif
