/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#ifndef JSTR_INTERNAL_SIMD_H
#define JSTR_INTERNAL_SIMD_H

#include "../macros.h"

#include "../pointer-arith.h"
#include "../stdstring.h"

JSTR_INTERNAL_BEGIN_DECLS

#define R JSTR_RESTRICT

#if JSTR_ARCH_X86_64
#	include <x86intrin.h>
#endif
#ifdef __AVX512BW__
#	include <immintrin.h>
typedef __m512i jstr_vvec_ty;
typedef uint64_t jstr_vmask_ty;
#	define LOAD(x)           _mm512_load_si512(x)
#	define LOADU(x)          _mm512_loadu_si512(x)
#	define STORE(dst, src)   _mm512_store_si512(dst, src)
#	define STOREU(dst, src)  _mm512_storeu_si512(dst, src)
#	define CMPEQ8_MASK(x, y) _mm512_cmpeq_epi8_mask(x, y) /* AVX512BW */
#	define SETZERO(x)        _mm512_setzero_si512(x)
#	define SETONE8(x)        _mm512_set1_epi8(x)
#	define AND(x, y)         _mm512_and_si512(x, y)
#	define ADD8(x, y)        _mm512_add_epi8(x, y) /* AVX512BW */
#	define SUB8(x, y)        _mm512_sub_epi8(x, y) /* AVX512BW */
#	ifdef __BMI__
#		define BLSR(x)  _blsr_u64(x)
#		define TZCNT(x) _tzcnt_u64(x)
#	endif
#	ifdef __LZCNT__
#		define LZCNT(x) _lzcnt_u64(x)
#	endif
#	ifdef __POPCNT__
#		define POPCNT(x) _mm_popcnt_u64(x)
#	endif
#elif defined __AVX2__
#	include <immintrin.h>
typedef __m256i jstr_vvec_ty;
typedef uint32_t jstr_vmask_ty;
#	define LOAD(x)           _mm256_load_si256(x)
#	define LOADU(x)          _mm256_loadu_si256(x)
#	define STORE(dst, src)   _mm256_store_si256(dst, src)
#	define STOREU(dst, src)  _mm256_storeu_si256(dst, src)
#	define CMPEQ8_MASK(x, y) _mm256_movemask_epi8(_mm256_cmpeq_epi8(x, y))
#	define SETZERO(x)        _mm256_setzero_si256(x)
#	define SETONE8(x)        _mm256_set1_epi8(x)
#	define AND(x, y)         _mm256_and_si256(x, y)
#	define ADD8(x, y)        _mm256_add_epi8(x, y)
#	define SUB8(x, y)        _mm256_sub_epi8(x, y)
#	define CMPEQ8(x, y)      _mm256_cmpeq_epi8(x, y)
#	define SAD8(x, y)        _mm256_sad_epu8(x, y)
#	define ADD64(x, y)       _mm256_add_epi64(x, y)
#	define MIN8(x, y)        _mm256_min_epu8(x, y)
#	define CMPGT8(x, y)      _mm256_cmpgt_epi8(x, y)
#	define CMPLT8(x, y)      CMPGT8(y, x)
#	ifdef __BMI__
#		define BLSR(x)  _blsr_u32(x)
#		define TZCNT(x) _tzcnt_u32(x)
#	endif
#	ifdef __LZCNT__
#		define LZCNT(x) _lzcnt_u32(x)
#	endif
#	ifdef __POPCNT__
#		define POPCNT(x) _mm_popcnt_u32(x)
#	endif
#elif defined __SSE2__
#	include <emmintrin.h>
typedef __m128i jstr_vvec_ty;
typedef uint16_t jstr_vmask_ty;
#	define LOAD(x)           _mm_load_si128(x)
#	define LOADU(x)          _mm_loadu_si128(x)
#	define STORE(dst, src)   _mm_store_si128(dst, src)
#	define STOREU(dst, src)  _mm_storeu_si128(dst, src)
#	define CMPEQ8_MASK(x, y) _mm_movemask_epi8(_mm_cmpeq_epi8(x, y))
#	define SETZERO(x)        _mm_setzero_si128(x)
#	define SETONE8(x)        _mm_set1_epi8(x)
#	define AND(x, y)         _mm_and_si128(x, y)
#	define ADD8(x, y)        _mm_add_epi8(x, y)
#	define SUB8(x, y)        _mm_sub_epi8(x, y)
#	define CMPEQ8(x, y)      _mm_cmpeq_epi8(x, y)
#	define SAD8(x, y)        _mm_sad_epu8(x, y)
#	define ADD64(x, y)       _mm_add_epi64(x, y)
#	define MIN8(x, y)        _mm_min_epu8(x, y)
#	define CMPGT8(x, y)      _mm_cmpgt_epi8(x, y)
#	define CMPLT8(x, y)      _mm_cmplt_epi8(x, y)
#	ifdef __BMI__
#		define TZCNT(x) _tzcnt_u16(x)
#	endif
#	ifdef __LZCNT__
#		ifdef __lzcnt16
#			define LZCNT(x) __lzcnt16(x)
#		endif
#	endif
#	ifdef __POPCNT__
#		define POPCNT(x) _mm_popcnt_u32(x)
#	endif
#endif
#define VEC       jstr_vvec_ty
#define VEC_SIZE  sizeof(VEC)
#define MASK      jstr_vmask_ty
#define MASK_SIZE sizeof(MASK)
#define ONES      ((MASK) - 1)
#if JSTR_ARCH_X86_64
#	ifndef LZCNT
#		define LZCNT(x) (MASK)((x) ? ((MASK)MASK_SIZE * CHAR_BIT - 1) - _bit_scan_reverse(x) : (MASK)MASK_SIZE * CHAR_BIT)
#	endif
#	ifndef TZCNT
#		define TZCNT(x) (MASK)((x) ? _bit_scan_forward(x) : (MASK)MASK_SIZE * CHAR_BIT)
#	endif
#endif
#ifndef BLSR
#	define BLSR(x) ((x) & ((x) - 1))
#endif

/**
 * @brief Copy the NUL-terminated source string @p src into @p dst, returning a pointer to the terminating NUL written in @p dst.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param dst Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param src Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @return Pointer to the terminating NUL written in @p dst.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_stpcpy: Copy a NUL-terminated string with vector
 *   loads and stores.
 *
 * @details Copies src into dst using a scalar alignment prologue, vector
 *   loads with aligned or unaligned stores, and a scalar tail. The fallback
 *   avoids libc stpcpy on platforms that lack it.
 *
 * @pre dst has room for strlen(src) + 1 bytes and the two ranges do not
 *   overlap.
 * @param dst Writable destination buffer.
 * @param src NUL-terminated source string.
 * @return Pointer to the terminating NUL written in dst.
 * @post dst holds a copy of src including its NUL terminator.
 * @par Side Effects:
 *   Writes the source bytes and terminator into dst.
 * @par Threading and Reentrancy:
 *   No shared state is used; reentrant with disjoint buffers. The caller must
 *   serialize access to dst.
 * @anchor spec_jstr_internal_simd_stpcpy
 * @note Aligned stores are selected when dst is vector-aligned, otherwise
 *   unaligned stores are used.
 */
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC
static char *
jstr_internal_simd_stpcpy(char *R dst, const char *R src)
JSTR_NOEXCEPT
{
	/* Fallback for platforms without libc stpcpy. Keep this single-pass
	 * vector form: a plain byte loop (musl-style) measures 10.5x slower
	 * than libc stpcpy and ~6x slower than this function on long strings
	 * (BENCHMARKS.md section 1b). */
	unsigned int i = JSTR_DIFF(JSTR_PTR_ALIGN_UP(src, VEC_SIZE), src);
	while (i--)
		if ((*dst++ = *src++) == '\0')
			return dst - 1;
	VEC sv;
	const VEC zv = SETZERO();
	if (JSTR_PTR_IS_ALIGNED(dst, VEC_SIZE))
		/* Aligned store to DST. */
		for (; !CMPEQ8_MASK(sv = LOAD((const VEC *)src), zv);
		     src += VEC_SIZE, dst += VEC_SIZE)
			STORE((VEC *)dst, sv);
	else
		/* Unaligned store to DST. */
		for (; !CMPEQ8_MASK(sv = LOAD((const VEC *)src), zv);
		     src += VEC_SIZE, dst += VEC_SIZE)
			STOREU((VEC *)dst, sv);
	while ((*dst++ = *src++)) {}
	return dst - 1;
}

#ifndef TZCNT

#	define JSTR_HAVENT_STRNCASECHR_SIMD   1
#	define JSTR_HAVENT_MEMCASECHR_SIMD    1
#	define JSTR_HAVENT_STRCHRNUL_SIMD     1
#	define JSTR_HAVENT_STRNCHR_SIMD       1
#	define JSTR_HAVENT_STRCASECHR_SIMD    1
#	define JSTR_HAVENT_STRCASECHRNUL_SIMD 1
#	define JSTR_HAVENT_STRCHRUL_SIMD      1

#else

/**
 * @brief Find the first occurrence of @p c (case-insensitive) in the first @p n bytes of @p s, returning a pointer to it or NULL if not found or NUL terminator reached.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @param n Byte/element count; may be 0.
 * @return Pointer to the first case-insensitive occurrence of @p c, or NULL if not found or the NUL terminator is reached.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_strncasechr: Find a byte case-insensitively
 *   within a bounded string.
 *
 * @details Compares vector bytes against the lowercase and uppercase forms of
 *   c and against NUL, starting from the vector-aligned block containing s
 *   and masking away bytes before s.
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
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. ASan/TSan
 *   instrumentation is suppressed where aligned vector loads touch bytes near
 *   the input object.
 * @anchor spec_jstr_internal_simd_strncasechr
 * @note The first vector load is aligned down to VEC_SIZE; bytes before s are
 *   read but discarded through the offset mask.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static char *
jstr_internal_simd_strncasechr(const char *s, int c, size_t n)
JSTR_NOEXCEPT
{
	if (jstr_unlikely(n == 0))
		return NULL;
	const char *end = s + n;
	MASK cm0, cm1, m, zm, i;
	VEC sv;
	const VEC cv0 = SETONE8((char)jstr_tolower(c));
	const VEC cv1 = SETONE8((char)jstr_toupper(c));
	const VEC zv = SETZERO();
	const unsigned int off = JSTR_DIFF(s, JSTR_PTR_ALIGN_DOWN(s, VEC_SIZE));
	s -= off;
	sv = LOAD((const VEC *)s);
	cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
	cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
	zm = (MASK)CMPEQ8_MASK(sv, zv);
	m = (cm0 | cm1 | zm) >> off;
	if (m) {
		i = off + TZCNT(m);
		goto ret_early;
	}
	do {
		s += VEC_SIZE;
		sv = LOAD((const VEC *)s);
		cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
		cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		m = cm0 | cm1 | zm;
	} while (!(m | (s >= end)));
	if (s >= end)
		return NULL;
	i = TZCNT(m);
ret_early:
	/* zm is OR-ed into m to stop at the terminator; only report an
	 * actual (non-NUL) match. */
	return (s + i < end && (unsigned char)s[i] != 0 && jstr_tolower((unsigned char)s[i]) == jstr_tolower((unsigned char)c))
	       ? (char *)s + i
	       : NULL;
}

/**
 * @brief Find the first occurrence of byte @p c in the first @p n bytes of @p s, returning a pointer to it or NULL if not found or NUL terminator reached.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @param n Byte/element count; may be 0.
 * @return Pointer to the first occurrence of @p c, or NULL if not found or the NUL terminator is reached.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_strnchr: Find a byte within a bounded string.
 *
 * @details Compares vector bytes against c and NUL, starting from the
 *   vector-aligned block containing s and masking away bytes before s.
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
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. ASan/TSan
 *   instrumentation is suppressed where aligned vector loads touch bytes near
 *   the input object.
 * @anchor spec_jstr_internal_simd_strnchr
 * @note The aligned-down first load may read bytes before s; the offset mask
 *   keeps them from being reported as matches.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static char *
jstr_internal_simd_strnchr(const char *s, int c, size_t n)
JSTR_NOEXCEPT
{
	if (jstr_unlikely(n == 0))
		return NULL;
	const char *end = s + n;
	MASK cm, m, zm, i;
	VEC sv;
	const VEC cv = SETONE8((char)c);
	const VEC zv = SETZERO();
	const unsigned int off = JSTR_DIFF(s, JSTR_PTR_ALIGN_DOWN(s, VEC_SIZE));
	s -= off;
	sv = LOAD((const VEC *)s);
	cm = (MASK)CMPEQ8_MASK(sv, cv);
	zm = (MASK)CMPEQ8_MASK(sv, zv);
	m = (cm | zm) >> off;
	if (m) {
		i = off + TZCNT(m);
		goto ret_early;
	}
	do {
		s += VEC_SIZE;
		sv = LOAD((const VEC *)s);
		cm = (MASK)CMPEQ8_MASK(sv, cv);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		m = cm | zm;
	} while (!(m | (s >= end)));
	if (s >= end)
		return NULL;
	i = TZCNT(m);
ret_early:
	/* zm is OR-ed into m to stop at the terminator; only report an
	 * actual (non-NUL) match. */
	return (s + i < end && (unsigned char)s[i] != 0 && (unsigned char)s[i] == (unsigned char)c)
	       ? (char *)s + i
	       : NULL;
}

/**
 * @brief Find the first occurrence of byte @p c in @p s, returning a pointer to it or to the terminating NUL if not found.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @return Pointer to the first occurrence of @p c, or to the terminating NUL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_strchrnul: Find a byte in a string, or return its
 *   terminating NUL.
 *
 * @details Compares vector bytes against c and NUL from the vector-aligned
 *   block containing s, masking away bytes before s, until one of the two
 *   bytes is found.
 *
 * @pre s points to a NUL-terminated string readable through its terminator.
 * @param s NUL-terminated string to search.
 * @param c Byte value to find.
 * @return Pointer to the first occurrence of c, or to the terminating NUL
 *   when c does not occur.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. ASan/TSan
 *   instrumentation is suppressed where aligned vector loads touch bytes near
 *   the input object.
 * @anchor spec_jstr_internal_simd_strchrnul
 * @note A miss returns the terminator address instead of NULL, matching the
 *   strchrnul convention.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static char *
jstr_internal_simd_strchrnul(const char *s, int c)
JSTR_NOEXCEPT
{
	MASK cm, m, zm;
	VEC sv;
	const VEC cv = SETONE8((char)c);
	const VEC zv = SETZERO();
	const unsigned int off = JSTR_DIFF(s, JSTR_PTR_ALIGN_DOWN(s, VEC_SIZE));
	s -= off;
	sv = LOAD((const VEC *)s);
	cm = (MASK)CMPEQ8_MASK(sv, cv);
	zm = (MASK)CMPEQ8_MASK(sv, zv);
	m = (cm | zm) >> off;
	if (m)
		return (char *)s + off + TZCNT(m);
	do {
		s += VEC_SIZE;
		sv = LOAD((const VEC *)s);
		cm = (MASK)CMPEQ8_MASK(sv, cv);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		m = cm | zm;
	} while (!m);
	return (char *)s + TZCNT(m);
}

/**
 * @brief Find the first occurrence of byte @p c in @p s, returning a pointer to it or NULL if not found.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @return Pointer to the first occurrence of @p c, or NULL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_strchr: Find a byte in a string, or report
 *   failure with NULL.
 *
 * @details Calls jstr_internal_simd_strchrnul and returns the resulting
 *   pointer only when the byte at it equals c.
 *
 * @pre s points to a NUL-terminated string readable through its terminator.
 * @param s NUL-terminated string to search.
 * @param c Byte value to find.
 * @return Pointer to the first occurrence of c, or NULL when c does not
 *   occur.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. ASan/TSan
 *   instrumentation is suppressed where aligned vector loads touch bytes near
 *   the input object.
 * @anchor spec_jstr_internal_simd_strchr
 * @note The terminator hit from the underlying strchrnul-style scan is
 *   converted to NULL here.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_ATTR_INLINE
static char *
jstr_internal_simd_strchr(const char *s, int c)
JSTR_NOEXCEPT
{
	s = jstr_internal_simd_strchrnul(s, c);
	return *s == (char)c ? (char *)s : NULL;
}

/**
 * @brief Find the first occurrence of byte @p c (case-insensitive) in @p s, returning a pointer to it or to the terminating NUL if not found.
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
 * @brief jstr_internal_simd_strcasechrnul: Find a byte case-insensitively in
 *   a string, or return its terminator.
 *
 * @details Compares vector bytes against the lowercase and uppercase forms of
 *   c and against NUL from the vector-aligned block containing s.
 *
 * @pre s points to a NUL-terminated string readable through its terminator.
 * @param s NUL-terminated string to search.
 * @param c Byte value to match case-insensitively.
 * @return Pointer to the first case-insensitive match, or to the terminating
 *   NUL when none occurs.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. ASan/TSan
 *   instrumentation is suppressed where aligned vector loads touch bytes near
 *   the input object.
 * @anchor spec_jstr_internal_simd_strcasechrnul
 * @note Both ASCII letter cases of c are tested; a miss is reported by
 *   returning the terminator address.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static char *
jstr_internal_simd_strcasechrnul(const char *s, int c)
JSTR_NOEXCEPT
{
	MASK m, cm0, cm1, zm;
	VEC sv;
	const VEC cv0 = SETONE8((char)jstr_tolower(c));
	const VEC cv1 = SETONE8((char)jstr_toupper(c));
	const VEC zv = SETZERO();
	const unsigned int off = JSTR_DIFF(s, JSTR_PTR_ALIGN_DOWN(s, VEC_SIZE));
	s -= off;
	sv = LOAD((const VEC *)s);
	zm = (MASK)CMPEQ8_MASK(sv, zv);
	cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
	cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
	m = (cm0 | cm1 | zm) >> off;
	if (m)
		return (char *)s + off + TZCNT(m);
	do {
		s += VEC_SIZE;
		sv = LOAD((const VEC *)s);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
		cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
		m = cm0 | cm1 | zm;
	} while (!m);
	return (char *)s + TZCNT(m);
}

/**
 * @brief Find the first occurrence of byte @p c (case-insensitive) in @p s, returning a pointer to it or NULL if not found.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @return Pointer to the first case-insensitive occurrence of @p c, or NULL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_strcasechr: Find a byte case-insensitively in a
 *   string, or report failure with NULL.
 *
 * @details Calls jstr_internal_simd_strcasechrnul and returns its pointer only
 *   when the byte at that address equals c exactly.
 *
 * @pre s points to a NUL-terminated string readable through its terminator.
 * @param s NUL-terminated string to search.
 * @param c Byte value whose exact occurrence is kept after the case-insensitive
 *   scan.
 * @return Pointer to the first exact-byte match found by that scan, or NULL
 *   when none occurs.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. ASan/TSan
 *   instrumentation is suppressed where aligned vector loads touch bytes near
 *   the input object.
 * @anchor spec_jstr_internal_simd_strcasechr
 * @note The underlying scan is case-insensitive, but the final comparison keeps
 *   only exact-byte hits; a terminator hit is also converted to NULL.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_ATTR_INLINE
static char *
jstr_internal_simd_strcasechr(const char *s, int c)
JSTR_NOEXCEPT
{
	s = jstr_internal_simd_strcasechrnul(s, c);
	return *s == (char)c ? (char *)s : NULL;
}

/**
 * @brief Find the first occurrence of byte @p c (case-insensitive) in the first @p n bytes of @p s, returning a pointer to it or NULL if not found.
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
 * @brief jstr_internal_simd_memcasechr: Find a byte case-insensitively in a
 *   bounded buffer.
 *
 * @details Compares vector bytes from the aligned block containing s against
 *   the lowercase and uppercase forms of c over exactly n bytes, masking away
 *   bytes before s.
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
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. ASan/TSan
 *   instrumentation is suppressed where aligned vector loads touch bytes near
 *   the input object.
 * @anchor spec_jstr_internal_simd_memcasechr
 * @note Unlike the string variants, NUL bytes are not special here and a miss
 *   is reported as NULL.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static void *
jstr_internal_simd_memcasechr(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	if (jstr_unlikely(n == 0))
		return NULL;
	const unsigned char *p = (const unsigned char *)s;
	const unsigned char *end = p + n;
	MASK cm0, cm1, m, i;
	VEC sv;
	const VEC cv0 = SETONE8((char)jstr_tolower(c));
	const VEC cv1 = SETONE8((char)jstr_toupper(c));
	const unsigned int off = JSTR_DIFF(p, JSTR_PTR_ALIGN_DOWN(p, VEC_SIZE));
	p -= off;
	sv = LOAD((const VEC *)p);
	cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
	cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
	m = (cm0 | cm1) >> off;
	if (m) {
		i = off + TZCNT(m);
		goto ret_early;
	}
	while ((p += VEC_SIZE) < end) {
		sv = LOAD((const VEC *)p);
		cm0 = (MASK)CMPEQ8_MASK(sv, cv0);
		cm1 = (MASK)CMPEQ8_MASK(sv, cv1);
		m = cm0 | cm1;
		if (m)
			goto ret;
	}
	return NULL;
ret:;
	i = TZCNT(m);
ret_early:
	return p + i < end ? (char *)p + i : NULL;
}

#endif

#ifndef LZCNT

#	define JSTR_HAVENT_MEMRCHR_SIMD 1

#else

JSTR_ATTR_ACCESS((__read_only__, 1, 3))
/**
 * @brief Find the last occurrence of byte @p c in the first @p n bytes of @p s, returning a pointer to it or NULL if not found.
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
 * @brief jstr_internal_simd_memrchr: Find the last occurrence of a byte in a
 *   bounded buffer.
 *
 * @details Loads full vectors wholly inside [s, s + n) backwards and scans
 *   the remaining bytes one at a time; the highest matching lane is returned.
 *
 * @pre When n > 0, s points to at least n readable bytes; n may be zero.
 * @param s Start of the bounded byte range to search.
 * @param c Byte value to find, converted to unsigned char.
 * @param n Number of bytes to search.
 * @return Pointer to the last matching byte in s[0..n), or NULL if none is
 *   found.
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. The
 *   sanitizer-suppression attribute is present although loads stay inside the
 *   input range.
 * @anchor spec_jstr_internal_simd_memrchr
 * @note Vector loads never start before s or run past s + n, so page
 *   boundaries at either end are safe despite the sanitizer-suppression
 *   attribute.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static void *
jstr_internal_simd_memrchr(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	if (jstr_unlikely(n == 0))
		return NULL;
	const unsigned char *const start = (const unsigned char *)s;
	const unsigned char *p = start + n;
	const VEC cv = SETONE8((char)c);
	/* Only load full vectors that lie entirely inside [start, start + n).
	 * Aligning down below `start` would read before the object (and can
	 * fault when the allocation starts on a page boundary). */
	while ((size_t)(p - start) >= VEC_SIZE) {
		p -= VEC_SIZE;
		const VEC sv = LOADU((const VEC *)p);
		const MASK m = (MASK)CMPEQ8_MASK(sv, cv);
		if (m)
			return (char *)p + (VEC_SIZE - 1) - LZCNT(m);
	}
	/* Scalar tail: avoids over-reading past `p` when n is not a multiple
	 * of VEC_SIZE. */
	while (p > start) {
		if (*--p == (unsigned char)c)
			return (char *)p;
	}
	return NULL;
}

#endif

#if !defined POPCNT

#	define JSTR_HAVENT_COUNTCHR_SIMD     1
#	define JSTR_HAVENT_COUNTCHR_LEN_SIMD 1

#else

/**
 * @brief Count occurrences of byte @p c in the NUL-terminated string @p s.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @return Number of occurrences of @p c in @p s.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static size_t
jstr_internal_simd_countchr(const char *s, int c)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	size_t cnt = 0;
	unsigned int i = JSTR_DIFF(JSTR_PTR_ALIGN_UP(p, VEC_SIZE), p);
	for (; i--; cnt += *p++ == (unsigned char)c)
		if (jstr_unlikely(*p == '\0'))
			return cnt;
	const VEC cv = SETONE8((char)c);
	const VEC zv = SETZERO();
	VEC sv;
	MASK m, zm;
#	ifdef __AVX512BW__
	unsigned int cnt0;
	for (;; p += VEC_SIZE, cnt += cnt0) {
		sv = LOAD((const VEC *)p);
		m = (MASK)CMPEQ8_MASK(sv, cv);
		zm = (MASK)CMPEQ8_MASK(sv, zv);
		cnt0 = m ? (unsigned int)POPCNT(m) : 0;
		if (zm)
			break;
	}
#	else
	VEC a, b, c2, d, zmin, t, acc = zv;
	uint64_t lanes[VEC_SIZE / sizeof(uint64_t)];
	size_t j, sum;
	for (;;) {
		if (jstr_likely(((uintptr_t)p & (JSTR_PAGE_SIZE - 1)) <= JSTR_PAGE_SIZE - 4 * VEC_SIZE)) {
			a = LOAD((const VEC *)p);
			b = LOAD((const VEC *)(p + VEC_SIZE));
			c2 = LOAD((const VEC *)(p + 2 * VEC_SIZE));
			d = LOAD((const VEC *)(p + 3 * VEC_SIZE));
			zmin = MIN8(MIN8(a, b), MIN8(c2, d));
			t = ADD64(ADD64(SAD8(CMPEQ8(a, cv), zv), SAD8(CMPEQ8(b, cv), zv)),
			          ADD64(SAD8(CMPEQ8(c2, cv), zv), SAD8(CMPEQ8(d, cv), zv)));
			if (CMPEQ8_MASK(zmin, zv))
				break;
			acc = ADD64(acc, t);
			p += 4 * VEC_SIZE;
		} else {
			sv = LOAD((const VEC *)p);
			if (CMPEQ8_MASK(sv, zv))
				break;
			acc = ADD64(acc, SAD8(CMPEQ8(sv, cv), zv));
			p += VEC_SIZE;
		}
	}
	memcpy(lanes, &acc, sizeof acc);
	for (j = 0, sum = 0; j < VEC_SIZE / sizeof(uint64_t); j++)
		sum += (size_t)lanes[j];
	cnt += sum / 255;
#	endif
	for (; *p; cnt += *p++ == (unsigned char)c) {}
	return cnt;
}

JSTR_ATTR_ACCESS((__read_only__, 1, 3))
/**
 * @brief Count occurrences of byte @p c in the first @p n bytes of @p s.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param c Input parameter.
 * @param n Byte/element count; may be 0.
 * @return Number of occurrences of @p c in the first @p n bytes of @p s.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_countchr_len: Count byte occurrences in a bounded
 *   buffer.
 *
 * @details Counts bytes equal to (unsigned char)c with a scalar alignment
 *   prologue, vector equality masks accumulated through POPCNT, and a scalar
 *   tail.
 *
 * @pre When n > 0, s points to at least n readable bytes; n may be zero.
 * @param s Start of the bounded byte range to scan.
 * @param c Byte value to count, converted to unsigned char.
 * @param n Number of bytes to scan.
 * @return Number of occurrences of c in s[0..n).
 * @post No caller-owned object is modified; ownership of all buffers stays
 *   with the caller.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. ASan/TSan
 *   instrumentation is suppressed where aligned vector loads touch bytes near
 *   the input object.
 * @anchor spec_jstr_internal_simd_countchr_len
 * @note Full VEC_SIZE blocks contribute their match count through a vector
 *   SAD accumulator on AVX2/SSE2 (popcount of the equality mask on AVX-512BW);
 *   the prologue and tail use scalar comparisons.
 */
JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static size_t
jstr_internal_simd_countchr_len(const void *s, int c, size_t n)
JSTR_NOEXCEPT
{
	const unsigned char *p = (const unsigned char *)s;
	size_t cnt = 0;
	unsigned int i = JSTR_DIFF(JSTR_PTR_ALIGN_UP(p, VEC_SIZE), p);
	for (; i--; --n, cnt += *p++ == (unsigned char)c)
		if (jstr_unlikely(n == 0))
			return cnt;
	const VEC cv = SETONE8((char)c);
	VEC sv;
	MASK m;
#	ifdef __AVX512BW__
	for (; n >= VEC_SIZE; n -= VEC_SIZE, p += VEC_SIZE) {
		sv = LOAD((const VEC *)p);
		m = (MASK)CMPEQ8_MASK(sv, cv);
		cnt += (MASK)POPCNT(m);
	}
#	else
	const VEC zv = SETZERO();
	VEC a, b, c2, d, acc = zv;
	uint64_t lanes[VEC_SIZE / sizeof(uint64_t)];
	size_t j, sum;
	for (; n >= 4 * VEC_SIZE; n -= 4 * VEC_SIZE, p += 4 * VEC_SIZE) {
		a = LOAD((const VEC *)p);
		b = LOAD((const VEC *)(p + VEC_SIZE));
		c2 = LOAD((const VEC *)(p + 2 * VEC_SIZE));
		d = LOAD((const VEC *)(p + 3 * VEC_SIZE));
		acc = ADD64(acc, ADD64(ADD64(SAD8(CMPEQ8(a, cv), zv), SAD8(CMPEQ8(b, cv), zv)),
		                      ADD64(SAD8(CMPEQ8(c2, cv), zv), SAD8(CMPEQ8(d, cv), zv))));
	}
	memcpy(lanes, &acc, sizeof acc);
	for (j = 0, sum = 0; j < VEC_SIZE / sizeof(uint64_t); j++)
		sum += (size_t)lanes[j];
	cnt += sum / 255;
	for (; n >= VEC_SIZE; n -= VEC_SIZE, p += VEC_SIZE) {
		sv = LOAD((const VEC *)p);
		m = (MASK)CMPEQ8_MASK(sv, cv);
		cnt += (MASK)POPCNT(m);
	}
#	endif
	for (; n--; cnt += *p++ == (unsigned char)c) {}
	return cnt;
}

#endif

#if defined CMPGT8 && defined CMPLT8 && defined AND && defined ADD8

/**
 * @brief Convert an ASCII vector of bytes to lowercase in-place logically, returning the converted vector.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param v Input parameter.
 * @return Vector @p v with ASCII letters converted to lowercase.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_tolower_vec: Fold an ASCII vector to lowercase.
 *
 * @details Builds a mask of lanes strictly greater than 'A' - 1 and less than
 *   'Z' + 1, then adds ('a' - 'A') only to the masked lanes.
 *
 * @pre v is any vector value; all lane patterns are valid.
 * @param v Input vector of bytes.
 * @return Vector v with ASCII uppercase lanes converted to lowercase.
 * @post The original vector is not modified; the converted value is returned.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_internal_simd_tolower_vec
 * @note Bytes outside the ASCII A-Z range are unchanged because only that
 *   range contributes to the mask.
 */
JSTR_ATTR_CONST
JSTR_ATTR_INLINE
static VEC
jstr_internal_simd_tolower_vec(const VEC v)
JSTR_NOEXCEPT
{
	const VEC gt_a = CMPGT8(v, SETONE8('A' - 1));
	const VEC lt_z = CMPLT8(v, SETONE8('Z' + 1));
	const VEC is_lower = AND(gt_a, lt_z);
	const VEC cvt = AND(is_lower, SETONE8('a' - 'A'));
	return ADD8(v, cvt);
}

/**
 * @brief Convert the first @p n bytes of @p s to lowercase in place.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param n Byte/element count; may be 0.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_tolowerstr_len: Lowercase the first n bytes of a
 *   string in place.
 *
 * @details Converts a scalar alignment prologue with jstr_tolower, folds full
 *   vectors with jstr_internal_simd_tolower_vec, then converts the remaining
 *   bytes with jstr_tolower.
 *
 * @pre s points to at least n writable bytes; n may be zero.
 * @param s Buffer whose first n bytes are converted.
 * @param n Number of bytes to convert.
 * @return None.
 * @post The first n bytes of s hold their lowercase forms; bytes beyond n are
 *   unchanged.
 * @par Side Effects:
 *   Writes only the first n bytes of s; no allocation or I/O.
 * @par Threading and Reentrancy:
 *   No shared state is used; the caller must serialize access to s. Vector
 *   loads and stores cover full blocks inside the first n bytes.
 * @anchor spec_jstr_internal_simd_tolowerstr_len
 * @note For NUL-terminated input use jstr_internal_simd_tolowerstr_p instead,
 *   which stops at the terminator.
 */
JSTR_FUNC_VOID
static void
jstr_internal_simd_tolowerstr_len(char *s, size_t n)
JSTR_NOEXCEPT
{
	int off = (int)JSTR_DIFF(JSTR_PTR_ALIGN_UP(s, VEC_SIZE), s);
	for (; off--; ++s) {
		if (n-- == 0)
			return;
		*s = (char)jstr_tolower(*s);
	}
	for (VEC sv; n >= VEC_SIZE; n -= VEC_SIZE, s += VEC_SIZE) {
		sv = LOAD((VEC *)s);
		STORE((VEC *)s, jstr_internal_simd_tolower_vec(sv));
	}
	for (; n--; ++s)
		*s = (char)jstr_tolower(*s);
}

/**
 * @brief Convert the NUL-terminated string @p s to lowercase in place, returning a pointer to its terminating NUL.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @return Pointer to the terminating NUL of @p s.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_tolowerstr_p: Lowercase a NUL-terminated string
 *   in place and return its terminator.
 *
 * @details Converts the scalar alignment prologue with jstr_tolower, folds
 *   full vectors with jstr_internal_simd_tolower_vec, and converts the
 *   trailing bytes until the NUL is reached.
 *
 * @pre s points to a writable NUL-terminated string.
 * @param s NUL-terminated string to convert.
 * @return Pointer to the terminating NUL of s.
 * @post All bytes before the terminator hold their lowercase forms and the
 *   NUL remains in place.
 * @par Side Effects:
 *   Writes the string content in place; no allocation or I/O.
 * @par Threading and Reentrancy:
 *   No shared state is used; the caller must serialize access to s. Vector
 *   loads and stores cover full blocks containing the terminator.
 * @anchor spec_jstr_internal_simd_tolowerstr_p
 * @note A terminator encountered in the scalar prologue returns immediately
 *   before any vector load.
 */
JSTR_FUNC_VOID
static char *
jstr_internal_simd_tolowerstr_p(char *s)
JSTR_NOEXCEPT
{
	int off = (int)JSTR_DIFF(JSTR_PTR_ALIGN_UP(s, VEC_SIZE), s);
	for (; off--; ++s)
		if ((*s = (char)jstr_tolower(*s)) == '\0')
			return s;
	const VEC zv = SETZERO();
	for (VEC sv; !CMPEQ8_MASK(sv = LOAD((VEC *)s), zv); s += VEC_SIZE)
		STORE((VEC *)s, jstr_internal_simd_tolower_vec(sv));
	for (; (*s = (char)jstr_tolower(*s)); ++s) {}
	return s;
}

#endif

#if defined CMPGT8 && defined CMPLT8 && defined AND && defined SUB8

/**
 * @brief Convert an ASCII vector of bytes to uppercase in-place logically, returning the converted vector.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param v Input parameter.
 * @return Vector @p v with ASCII letters converted to uppercase.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_toupper_vec: Fold an ASCII vector to uppercase.
 *
 * @details Builds a mask of lanes strictly greater than 'a' - 1 and less than
 *   'z' + 1, then subtracts ('a' - 'A') only from the masked lanes.
 *
 * @pre v is any vector value; all lane patterns are valid.
 * @param v Input vector of bytes.
 * @return Vector v with ASCII lowercase lanes converted to uppercase.
 * @post The original vector is not modified; the converted value is returned.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_internal_simd_toupper_vec
 * @note Bytes outside the ASCII a-z range are unchanged because only that
 *   range contributes to the mask.
 */
JSTR_ATTR_CONST
JSTR_ATTR_INLINE
static VEC
jstr_internal_simd_toupper_vec(const VEC v)
JSTR_NOEXCEPT
{
	const VEC gt_a = CMPGT8(v, SETONE8('a' - 1));
	const VEC lt_z = CMPLT8(v, SETONE8('z' + 1));
	const VEC is_upper = AND(gt_a, lt_z);
	const VEC cvt = AND(is_upper, SETONE8('a' - 'A'));
	return SUB8(v, cvt);
}

#endif

#if defined CMPGT8 && defined CMPLT8 && defined AND && defined ADD8 && defined SUB8

/**
 * @brief Convert the first @p n bytes of @p s to uppercase in place.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param n Byte/element count; may be 0.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_toupperstr_len: Uppercase the first n bytes of a
 *   string in place.
 *
 * @details Converts a scalar alignment prologue with jstr_toupper, folds full
 *   vectors with jstr_internal_simd_toupper_vec, then converts the remaining
 *   bytes with jstr_toupper.
 *
 * @pre s points to at least n writable bytes; n may be zero.
 * @param s Buffer whose first n bytes are converted.
 * @param n Number of bytes to convert.
 * @return None.
 * @post The first n bytes of s hold their uppercase forms; bytes beyond n are
 *   unchanged.
 * @par Side Effects:
 *   Writes only the first n bytes of s; no allocation or I/O.
 * @par Threading and Reentrancy:
 *   No shared state is used; the caller must serialize access to s. Vector
 *   loads and stores cover full blocks inside the first n bytes.
 * @anchor spec_jstr_internal_simd_toupperstr_len
 * @note For NUL-terminated input use jstr_internal_simd_toupperstr_p instead,
 *   which stops at the terminator.
 */
JSTR_FUNC_VOID
static void
jstr_internal_simd_toupperstr_len(char *s, size_t n)
JSTR_NOEXCEPT
{
	int off = (int)JSTR_DIFF(JSTR_PTR_ALIGN_UP(s, VEC_SIZE), s);
	for (; off--; ++s) {
		if (n-- == 0)
			return;
		*s = (char)jstr_toupper(*s);
	}
	for (VEC sv; n >= VEC_SIZE; n -= VEC_SIZE, s += VEC_SIZE) {
		sv = LOAD((VEC *)s);
		STORE((VEC *)s, jstr_internal_simd_toupper_vec(sv));
	}
	for (; n--; ++s)
		*s = (char)jstr_toupper(*s);
}

/**
 * @brief Convert the NUL-terminated string @p s to uppercase in place, returning a pointer to its terminating NUL.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param s Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @return Pointer to the terminating NUL of @p s.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_toupperstr_p: Uppercase a NUL-terminated string
 *   in place and return its terminator.
 *
 * @details Converts the scalar alignment prologue with jstr_toupper, folds
 *   full vectors with jstr_internal_simd_toupper_vec, and converts the
 *   trailing bytes until the NUL is reached.
 *
 * @pre s points to a writable NUL-terminated string.
 * @param s NUL-terminated string to convert.
 * @return Pointer to the terminating NUL of s.
 * @post All bytes before the terminator hold their uppercase forms and the
 *   NUL remains in place.
 * @par Side Effects:
 *   Writes the string content in place; no allocation or I/O.
 * @par Threading and Reentrancy:
 *   No shared state is used; the caller must serialize access to s. Vector
 *   loads and stores cover full blocks containing the terminator.
 * @anchor spec_jstr_internal_simd_toupperstr_p
 * @note A terminator encountered in the scalar prologue returns immediately
 *   before any vector load.
 */
JSTR_FUNC_VOID
static char *
jstr_internal_simd_toupperstr_p(char *s)
JSTR_NOEXCEPT
{
	int off = (int)JSTR_DIFF(JSTR_PTR_ALIGN_UP(s, VEC_SIZE), s);
	for (; off--; ++s)
		if ((*s = (char)jstr_toupper(*s)) == '\0')
			return s;
	const VEC zv = SETZERO();
	for (VEC sv; !CMPEQ8_MASK(sv = LOAD((VEC *)s), zv); s += VEC_SIZE)
		STORE((VEC *)s, jstr_internal_simd_toupper_vec(sv));
	for (; (*s = (char)jstr_toupper(*s)); ++s) {}
	return s;
}

#endif

#if (!defined(TZCNT) || !defined(BLSR))
#	define JSTR_HAVENT_MEMMEM_SIMD 1
#endif

#ifndef JSTR_HAVENT_MEMMEM_SIMD
#	define FIND_MATCH()                                                                        \
		do {                                                                                \
			if (jstr_likely(JSTR_PTR_NOT_CROSSING_PAGE(p, VEC_SIZE, JSTR_PAGE_SIZE))) { \
				hv = LOADU((const VEC *)p);                                         \
				cmpm = (MASK)CMPEQ8_MASK(hv, nv) << matchsh;                        \
				if (cmpm == matchm)                                                 \
					return (ret_ty)p;                                           \
			} else {                                                                    \
				if (!memcmp((const char *)p, (const char *)ne, ne_len))             \
					return (ret_ty)p;                                           \
			}                                                                           \
		} while (0)

JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_ATTR_ACCESS((__read_only__, 1, 2))
JSTR_ATTR_ACCESS((__read_only__, 3, 4))
/**
 * @brief Find the first occurrence of needle @p ne (length @p ne_len) in haystack @p hs (length @p hs_len), returning a pointer to it or NULL.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param hs Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param hs_len Byte/element count; may be 0.
 * @param ne Pointer parameter; must be non-NULL (caller guarantees) unless length is 0.
 * @param ne_len Byte/element count; may be 0.
 * @return Pointer to the first occurrence of @p ne in @p hs, or NULL if not found.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_internal_simd_memmem: Find a bounded needle in a bounded
 *   haystack.
 *
 * @details Special-cases zero and one-byte needles, skips to the first needle
 *   byte with memchr, selects a unique byte pair in the needle, then uses
 *   vector equality masks with a memcmp fallback when a vector load would
 *   cross a page boundary.
 *
 * @pre hs and ne are readable for hs_len and ne_len bytes respectively;
 *   lengths may be zero.
 * @param hs Start of the haystack byte range.
 * @param hs_len Length in bytes of the haystack.
 * @param ne Start of the needle byte range.
 * @param ne_len Length in bytes of the needle.
 * @return Pointer to the first occurrence of ne in hs, or NULL if none is
 *   found.
 * @post An empty needle returns hs and a needle longer than the haystack
 *   returns NULL before any vector work.
 * @par Side Effects:
 *   None; the helper reads its inputs and returns a value.
 * @par Threading and Reentrancy:
 *   No shared mutable state and no allocation or I/O; reentrant. The
 *   sanitizer-suppression attribute accompanies page-aware vector loads and
 *   memcmp fallbacks.
 * @anchor spec_jstr_internal_simd_memmem
 * @note The page-crossing check falls back to memcmp so vector loads stay
 *   inside mapped pages despite sanitizer suppression.
 */
JSTR_FUNC_PURE
static void *
jstr_internal_simd_memmem(const void *hs, size_t hs_len, const void *ne, size_t ne_len)
JSTR_NOEXCEPT
{
	typedef void *ret_ty;
	if (ne_len == 1)
		return (ret_ty)memchr(hs, *(unsigned char *)ne, hs_len);
	if (jstr_unlikely(ne_len == 0))
		return (ret_ty)hs;
	if (jstr_unlikely(hs_len < ne_len))
		return NULL;
	/* Skip to the first occurrence of NE's first byte before entering the
	 * vector loop. The pair mask below can only fire at or after that
	 * position, and libc memchr is a wider scan than our 16-byte loop.
	 * When the first byte is at offset 0 this costs one call. */
	{
		const unsigned char *const hs0 = (const unsigned char *)hs;
		const unsigned char *f = (const unsigned char *)memchr(hs0, *(const unsigned char *)ne, hs_len - ne_len + 1);
		if (f == NULL)
			return NULL;
		hs_len -= (size_t)JSTR_DIFF(f, hs0);
		hs = f;
	}
	VEC hv0, hv1;
	MASK i, hm0, hm1, m;
	VEC hv, nv;
	MASK cmpm;
	const unsigned char *h = (const unsigned char *)hs;
	const unsigned char *end = h + hs_len - ne_len;
	/* Find a unique character pair in NE. For example, "ab" in
	 * "aaaaaaaaaaaaaaaabbbbcccc". */
	const unsigned char *p = (const unsigned char *)ne + 1;
	size_t n = ne_len - 2;
	for (const int c = *(unsigned char *)ne; n-- && *p == c; ++p) {}
	/* N must be the "ab", not the "bb". */
	n = JSTR_DIFF(p, ne) - 1;
	h += n;
	const unsigned int matchsh = ne_len < VEC_SIZE ? VEC_SIZE - ne_len : 0;
	const MASK matchm = ONES << matchsh;
	const VEC nv0 = SETONE8(*((char *)ne + n));
	const VEC nv1 = SETONE8(*((char *)ne + n + 1));
	if (JSTR_PTR_NOT_CROSSING_PAGE(ne, VEC_SIZE, JSTR_PAGE_SIZE) || ne_len == VEC_SIZE)
		nv = LOADU((const VEC *)ne);
	else
		memcpy(&nv, ne, JSTR_MIN(ne_len, VEC_SIZE));
	const unsigned int off_s = JSTR_DIFF(h, JSTR_PTR_ALIGN_DOWN(h, VEC_SIZE));
	unsigned int off_e = (JSTR_DIFF(end, (h - n)) < VEC_SIZE) ? VEC_SIZE - (unsigned int)(end - (h - n)) - 1 : 0;
	h -= off_s;
	hv0 = LOAD((const VEC *)h);
	hm0 = (MASK)CMPEQ8_MASK(hv0, nv0);
	hm1 = (MASK)CMPEQ8_MASK(hv0, nv1) >> 1;
	/* Clear matched bits that are out of bounds. */
	m = ((hm0 & hm1) >> off_s) & (ONES >> off_e);
	while (m) {
		i = TZCNT(m);
		m = BLSR(m);
		p = h + off_s + i - n;
		FIND_MATCH();
	}
	h += VEC_SIZE - 1;
	for (; h - n + VEC_SIZE <= end; h += VEC_SIZE) {
		hv0 = LOADU((const VEC *)h);
		hv1 = LOAD((const VEC *)(h + 1));
		hm0 = (MASK)CMPEQ8_MASK(hv0, nv0);
		hm1 = (MASK)CMPEQ8_MASK(hv1, nv1);
		m = hm0 & hm1;
		while (m) {
match:
			i = TZCNT(m);
			m = BLSR(m);
			p = h + i - n;
			FIND_MATCH();
		}
	}
	if (h - n <= end) {
		off_e = VEC_SIZE - (unsigned int)(end - (h - n)) - 1;
		hv0 = LOADU((const VEC *)h);
		hv1 = LOAD((const VEC *)(h + 1));
		hm0 = (MASK)CMPEQ8_MASK(hv0, nv0);
		hm1 = (MASK)CMPEQ8_MASK(hv1, nv1);
		m = hm0 & hm1 & (ONES >> off_e);
		if (m)
			goto match;
	}
	return NULL;
}
#endif

#undef FIND_MATCH
#undef ONES
#undef LOAD
#undef LOADU
#undef STORE
#undef STOREU
#undef CMPEQ8_MASK
#undef SETZERO
#undef SETONE8
#undef AND
#undef ADD8
#undef SUB8
#undef BLSR
#undef TZCNT
#undef LZCNT
#undef POPCNT

#undef R

JSTR_INTERNAL_END_DECLS

#endif /* JSTR_INTERNAL_SIMD_H */
