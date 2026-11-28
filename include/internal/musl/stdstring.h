
#ifndef JSTR_INTERNAL_MUSL_H
#define JSTR_INTERNAL_MUSL_H

#include "../../macros.h"

#ifndef JSTR_HAVE_SIMD
#	if defined __AVX512BW__ || defined __AVX2__ || defined __SSE2__
#		define JSTR_HAVE_SIMD 1
#		include "../simd.h"
#	endif
#endif

JSTR_INTERNAL_BEGIN_DECLS
#include <limits.h>
JSTR_INTERNAL_END_DECLS

#include "../../ctype.h"
#include "../../stdstring.h"

#define SS         (sizeof(size_t))
#define ALIGN      (sizeof(size_t) - 1)
#define ONES       ((size_t)-1 / UCHAR_MAX)
#define HIGHS      (ONES * (UCHAR_MAX / 2 + 1))
#define HASZERO(x) (((x) - ONES) & ~(x) & HIGHS)

JSTR_INTERNAL_BEGIN_DECLS

JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_ATTR_ACCESS((__read_only__, 1, 3))
/**
 * @brief Find the last occurrence of byte @p c in the first @p n bytes of @p s (musl scalar implementation), returning a pointer or NULL.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @param n Byte/element count; may be 0.
 * @return Pointer to the last occurrence of @p c in the first @p n bytes, or NULL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_memrchr_musl: Search backwards for the last byte equal
 *   to c in a bounded buffer.
 *
 * @details Scans s[0..n) backwards for the last byte equal to (unsigned
 *   char)c. With JSTR_HAVE_ATTR_MAY_ALIAS it aligns down from the end, uses
 *   word comparisons, then finishes with a scalar loop.
 *
 * @pre When n > 0, s points to at least n readable bytes; n may be zero.
 * @param s Start of the bounded byte range to search.
 * @param c Byte value to find, converted to unsigned char.
 * @param n Number of bytes to search.
 * @return Pointer to the last matching byte in s[0..n), or NULL when no byte
 *   matches (including n == 0).
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_memrchr_musl
 * @note The word-at-a-time path is compiled only with
 *   JSTR_HAVE_ATTR_MAY_ALIAS; the scalar tail covers the remaining bytes.
 */
JSTR_FUNC_PURE
static void *
jstr_internal_memrchr_musl(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s + n - 1;
	c = (unsigned char)c;
#if JSTR_HAVE_ATTR_MAY_ALIAS
	for (; (uintptr_t)(p + 1) & ALIGN; n--, p--) {
		if (jstr_unlikely(n == 0))
			return NULL;
		if (*p == c)
			return (char *)p;
	}
	if (n >= SS && *p != c) {
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
		const word *ws = (const word *)(p - SS + 1);
		const size_t k = ONES * (unsigned char)c;
		for (word w = *ws; n >= SS && !HASZERO(w ^ k); w = *--ws, n -= SS) {}
		p = (unsigned char *)ws + SS - 1;
	}
#endif
	for (; n--; p--)
		if (*p == c)
			return (char *)p;
	return NULL;
}

/**
 * @brief Find the first occurrence of byte @p c (case-insensitive) in @p s, returning a pointer to it or to the terminating NUL (musl scalar).
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @return Pointer to the first case-insensitive occurrence of @p c, or to the terminating NUL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_strcasechrnul_musl: Find a byte case-insensitively in
 *   a NUL-terminated string, or its terminator.
 *
 * @details Scans s forward for the first byte matching jstr_tolower(c) or
 *   jstr_toupper(c). Word loads are used when JSTR_HAVE_ATTR_MAY_ALIAS is
 *   available and the scan stops at the terminating NUL.
 *
 * @pre s points to a NUL-terminated string readable through its terminator.
 * @param s NUL-terminated string to search.
 * @param c Byte value to match case-insensitively.
 * @return Pointer to the first case-insensitive match, or to the terminating
 *   NUL when none occurs.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_strcasechrnul_musl
 * @note A miss is reported by returning the terminator address rather than
 *   NULL; that address holds the NUL byte.
 */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC_PURE
static char *
jstr_internal_strcasechrnul_musl(const char *s, int c)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	c = jstr_tolower(c);
#if JSTR_HAVE_ATTR_MAY_ALIAS
	typedef size_t JSTR_ATTR_MAY_ALIAS word;
	for (; (uintptr_t)p % ALIGN; p++)
		if (jstr_unlikely(*p == '\0') || jstr_tolower(*p) == c)
			return (char *)p;
	const size_t k = ONES * (unsigned char)c;
	const size_t l = ONES * (unsigned char)jstr_toupper(c);
	const word *ws = (word *)p;
	for (word w = *ws; !HASZERO(w) && !HASZERO(w ^ k) && !HASZERO(w ^ l); w = *++ws) {}
	p = (unsigned char *)ws;
#endif
	for (; *p && jstr_tolower(*p) != c; p++) {}
	return (char *)p;
}

/**
 * @brief Find the first occurrence of byte @p c (case-insensitive) in the first @p n bytes of @p s (musl scalar), returning a pointer or NULL.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @param n Byte/element count; may be 0.
 * @return Pointer to the first case-insensitive occurrence of @p c in the first @p n bytes, or NULL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_memcasechr_musl: Find a byte case-insensitively in a
 *   bounded buffer.
 *
 * @details Scans exactly n bytes of s for the first byte matching
 *   jstr_tolower(c) or jstr_toupper(c). Word loads are used when available
 *   and NUL bytes have no special meaning.
 *
 * @pre When n > 0, s points to at least n readable bytes; n may be zero.
 * @param s Start of the bounded byte range to search.
 * @param c Byte value to match case-insensitively.
 * @param n Number of bytes to search.
 * @return Pointer to the first case-insensitive match in s[0..n), or NULL if
 *   none is found.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_memcasechr_musl
 * @note Unlike the strcasechrnul variant, this bounded form treats NUL as an
 *   ordinary byte and returns NULL on a miss.
 */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC_PURE
static void *
jstr_internal_memcasechr_musl(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	c = jstr_tolower(c);
#if JSTR_HAVE_ATTR_MAY_ALIAS
	if (n >= sizeof(size_t) && jstr_tolower(*p) != c) {
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
		for (; (uintptr_t)p % ALIGN; n--, ++p) {
			if (jstr_unlikely(n == 0))
				return NULL;
			if (jstr_tolower(*p) == c)
				return (char *)p;
		}
		const size_t k = ONES * (unsigned char)c;
		const size_t l = ONES * (unsigned char)jstr_toupper(c);
		const word *ws = (word *)p;
		for (word w = *ws; n >= sizeof(size_t) && !HASZERO(w ^ k) && !HASZERO(w ^ l); n -= sizeof(size_t), w = *++ws) {}
		p = (unsigned char *)ws;
	}
#endif
	for (; n && jstr_tolower(*p) != c; n--, ++p) {}
	return n ? (void *)p : NULL;
}

/**
 * @brief Find the first occurrence of byte @p c in the first @p n bytes of @p s (musl scalar), returning a pointer or NULL.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @param n Byte/element count; may be 0.
 * @return Pointer to the first occurrence of @p c in the first @p n bytes, or NULL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_strnchr_musl: Find a byte in a string within an
 *   explicit length limit.
 *
 * @details Scans at most n bytes of s for c, stopping at the first NUL or the
 *   length limit. Word comparisons are used when JSTR_HAVE_ATTR_MAY_ALIAS is
 *   available.
 *
 * @pre s points to readable bytes up to the first NUL or n bytes, whichever
 *   comes first; n may be zero.
 * @param s String to search.
 * @param c Byte value to find.
 * @param n Maximum number of bytes to search.
 * @return Pointer to the first matching byte before the NUL and within n
 *   bytes, or NULL.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_strnchr_musl
 * @note A NUL byte ends the search even when c is zero, so a zero needle byte
 *   never matches the terminator.
 */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC_PURE
static char *
jstr_internal_strnchr_musl(const char *s, int c, size_t n)
JSTR_NOEXCEPT
{
#if JSTR_HAVE_ATTR_MAY_ALIAS
	for (; (uintptr_t)s & ALIGN; n--, s++) {
		if (jstr_unlikely(*s == '\0') || jstr_unlikely(n == 0))
			return NULL;
		if (*s == (char)c)
			return (char *)s;
	}
	if (n >= SS && *s != (char)c) {
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
		const size_t k = ONES * (unsigned char)c;
		const word *ws = (const word *)s;
		for (word w = *ws; n >= SS && !HASZERO(w) && !HASZERO(w ^ k); w = *++ws, n -= SS) {}
		s = (const char *)ws;
	}
#endif
	for (; n && *s && *s != (char)c; s++, n--) {}
	return (n && *s) ? (char *)s : NULL;
}

/**
 * @brief Find the first occurrence of byte @p c (case-insensitive) in the first @p n bytes of @p s (musl scalar), returning a pointer or NULL.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @param n Byte/element count; may be 0.
 * @return Pointer to the first case-insensitive occurrence of @p c in the first @p n bytes, or NULL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_strncasechr_musl: Find a byte case-insensitively in a
 *   string within an explicit length limit.
 *
 * @details Scans at most n bytes of s for the lowercase or uppercase form of
 *   c, stopping at the first NUL or the length limit. Word comparisons are
 *   used when available.
 *
 * @pre s points to readable bytes up to the first NUL or n bytes, whichever
 *   comes first; n may be zero.
 * @param s String to search.
 * @param c Byte value to match case-insensitively.
 * @param n Maximum number of bytes to search.
 * @return Pointer to the first case-insensitive match before the NUL and
 *   within n bytes, or NULL.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_strncasechr_musl
 * @note Case folding uses the internal ASCII jstr_tolower and jstr_toupper
 *   helpers; the NUL byte remains a hard stop.
 */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC_PURE
static char *
jstr_internal_strncasechr_musl(const char *s, int c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	c = jstr_tolower(c);
#if JSTR_HAVE_ATTR_MAY_ALIAS
	for (; (uintptr_t)p & ALIGN; n--, p++) {
		if (jstr_unlikely(*p == '\0') || jstr_unlikely(n == 0))
			return NULL;
		if (jstr_tolower(*p) == c)
			return (char *)p;
	}
	if (n >= SS && jstr_tolower(*p) != c) {
		typedef size_t JSTR_ATTR_MAY_ALIAS word;
		const size_t k = ONES * (unsigned char)c;
		const size_t l = ONES * (unsigned char)jstr_toupper(c);
		const word *ws = (const word *)p;
		for (word w = *ws; n >= SS && !HASZERO(w) && !HASZERO(w ^ k) && !HASZERO(w ^ l); w = *++ws, n -= SS) {}
		p = (const unsigned char *)ws;
	}
#endif
	for (; n && *p && jstr_tolower(*p) != c; p++, n--) {}
	return (n && *p) ? (char *)p : NULL;
}

#define BITOP(a, b, op) \
	((a)[(size_t)(b) / (8 * sizeof *(a))] op(size_t) 1 << ((size_t)(b) % (8 * sizeof *(a))))

/**
 * @brief Count the number of leading bytes of @p s (up to @p n) that are in @p c (musl scalar).
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param n Byte/element count; may be 0.
 * @return Number of leading bytes of @p s (up to @p n) that are in @p c.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_memspn_musl: Count leading bytes of a bounded buffer
 *   that belong to a byte set.
 *
 * @details Counts leading bytes of s[0..n) found in the NUL-terminated set c.
 *   A one-byte set uses direct comparison; longer sets build a 256-bit stack
 *   byteset with BITOP.
 *
 * @pre c points to a NUL-terminated byte set and, when n > 0, s points to at
 *   least n readable bytes.
 * @param s Start of the bounded byte range to scan.
 * @param c NUL-terminated set of accepted bytes.
 * @param n Number of bytes to scan.
 * @return Number of leading bytes of s[0..n) that occur in c.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_memspn_musl
 * @note An empty set c returns 0 immediately without reading s.
 */
JSTR_FUNC_PURE
static size_t
jstr_internal_memspn_musl(const void *s, const char *c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char *a = p;
	if (!c[0])
		return 0;
	if (!c[1]) {
		for (; n && *p == *c; p++, n--) {}
		return (size_t)(p - a);
	}
	size_t byteset[32 / sizeof(size_t)];
	memset(byteset, 0, sizeof byteset);
	for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}
	for (; n-- && BITOP(byteset, *(unsigned char *)p, &); p++) {}
	return (size_t)(p - a);
}

/**
 * @brief Count the number of leading bytes of @p s (up to @p n) that are not in @p c (musl scalar).
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param n Byte/element count; may be 0.
 * @return Number of leading bytes of @p s (up to @p n) that are not in @p c.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_memcspn_musl: Count leading bytes of a bounded buffer
 *   that are absent from a byte set.
 *
 * @details Counts leading bytes of s[0..n) absent from the NUL-terminated set
 *   c. A one-byte set uses memchr; longer sets build a 256-bit stack byteset
 *   with BITOP.
 *
 * @pre c points to a NUL-terminated byte set and, when n > 0, s points to at
 *   least n readable bytes.
 * @param s Start of the bounded byte range to scan.
 * @param c NUL-terminated set of excluded bytes.
 * @param n Number of bytes to scan.
 * @return Number of leading bytes of s[0..n) that do not occur in c.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_memcspn_musl
 * @note An empty set c returns the full length n.
 */
JSTR_FUNC_PURE
static size_t
jstr_internal_memcspn_musl(const void *s, const char *c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char *a = p;
	if (!c[0])
		return n;
	if (!c[1]) {
		p = (const unsigned char *)memchr(p, *c, n);
		return (p ? (size_t)(p - a) : n);
	}
	size_t byteset[32 / sizeof(size_t)];
	memset(byteset, 0, sizeof byteset);
	for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}
	for (; n-- && !BITOP(byteset, *(unsigned char *)p, &); p++) {}
	return (size_t)(p - a);
}

/**
 * @brief Count trailing bytes of @p s (length @p n) that are in @p c, returning the remaining prefix length (musl scalar).
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param n Byte/element count; may be 0.
 * @return Remaining prefix length after trailing bytes in @p c.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_memrspn_musl: Measure the prefix left after trailing
 *   bytes belonging to a set.
 *
 * @details Scans backwards from the last byte of s[0..n) while bytes occur in
 *   the NUL-terminated set c. A one-byte set uses direct comparison; longer
 *   sets use a stack byteset.
 *
 * @pre c points to a NUL-terminated byte set and, when n > 0, s points to at
 *   least n readable bytes.
 * @param s Start of the bounded byte range to scan.
 * @param c NUL-terminated set of trailing bytes.
 * @param n Number of bytes to scan.
 * @return Length of the prefix before the trailing run of bytes in c.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_memrspn_musl
 * @note An empty set or n == 0 yields 0, unlike the forward memcspn variant
 *   which yields n.
 */
JSTR_FUNC_PURE
static size_t
jstr_internal_memrspn_musl(const void *s, const char *c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	if (!c[0] || !n)
		return 0;
	p += (n - 1);
	if (!c[1]) {
		for (; n && *p == *c; n--, p--) {}
		return n;
	}
	size_t byteset[32 / sizeof(size_t)];
	memset(byteset, 0, sizeof byteset);
	for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}
	for (; n && BITOP(byteset, *(unsigned char *)p, &); n--, p--) {}
	return n;
}

/**
 * @brief Count trailing bytes of @p s (length @p n) that are not in @p c, returning the remaining prefix length (musl scalar).
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param n Byte/element count; may be 0.
 * @return Remaining prefix length after trailing bytes not in @p c.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_memrcspn_musl: Measure the prefix left after trailing
 *   bytes absent from a set.
 *
 * @details Scans backwards over s[0..n) while bytes are absent from the
 *   NUL-terminated set c. A one-byte set delegates to memrchr, the SIMD
 *   helper, or the musl reverse search; longer sets use a stack byteset.
 *
 * @pre c points to a NUL-terminated byte set and, when n > 0, s points to at
 *   least n readable bytes.
 * @param s Start of the bounded byte range to scan.
 * @param c NUL-terminated set of excluded bytes.
 * @param n Number of bytes to scan.
 * @return Length of the prefix before the trailing run of bytes not in c.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper only reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state; safe for concurrent read-only use and reentrant
 *   when inputs are not mutated concurrently.
 * @anchor spec_jstr_internal_memrcspn_musl
 * @note An empty set yields the full length n; a one-byte set delegates to
 *   the configured reverse-search implementation.
 */
JSTR_FUNC_PURE
static size_t
jstr_internal_memrcspn_musl(const void *s, const char *c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	if (!c[0])
		return n;
	if (!n)
		return 0;
	if (!c[1]) {
#if JSTR_HAVE_MEMRCHR
		p = (const unsigned char *)memrchr(p, *c, n);
#elif JSTR_HAVE_SIMD
		p = (const unsigned char *)jstr_internal_simd_memrchr(p, *c, n);
#else
		p = (const unsigned char *)jstr_internal_memrchr_musl(p, *c, n);
#endif
		return p ? (size_t)(p - (const unsigned char *)s + 1) : 0;
	}
	p += (n - 1);
	size_t byteset[32 / sizeof(size_t)];
	memset(byteset, 0, sizeof byteset);
	for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}
	for (; n && !BITOP(byteset, *(unsigned char *)p, &); n--, p--) {}
	return n;
}

#undef BITOP

JSTR_INTERNAL_END_DECLS

#undef SS
#undef ALIGN
#undef ONES
#undef HIGHS
#undef HASZERO

#endif /* JSTR_INTERNAL_MUSL_H */
