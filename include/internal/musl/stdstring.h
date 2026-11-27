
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
 * @brief jstr_internal_memrchr_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_memrchr_musl
 * @note See header contract and implementation for details.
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
 * @brief jstr_internal_strcasechrnul_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_strcasechrnul_musl
 * @note See header contract and implementation for details.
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
 * @brief jstr_internal_memcasechr_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_memcasechr_musl
 * @note See header contract and implementation for details.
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
 * @brief jstr_internal_strnchr_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_strnchr_musl
 * @note See header contract and implementation for details.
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
 * @brief jstr_internal_strncasechr_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_strncasechr_musl
 * @note See header contract and implementation for details.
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
 * @brief jstr_internal_memspn_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_memspn_musl
 * @note See header contract and implementation for details.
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
 * @brief jstr_internal_memcspn_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_memcspn_musl
 * @note See header contract and implementation for details.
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
 * @brief jstr_internal_memrspn_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_memrspn_musl
 * @note See header contract and implementation for details.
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
 * @brief jstr_internal_memrcspn_musl: <purpose>.
 *
 * @details <description>.
 *
 * @pre <preconditions>.
 * @post <postconditions>.
 * @par Side Effects:
 *   <none or describe>.
 * @par Threading and Reentrancy:
 *   <threading/reentrancy>.
 * @anchor spec_jstr_internal_memrcspn_musl
 * @note See header contract and implementation for details.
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
