/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#ifndef JSTR_ITOA_H
#	define JSTR_ITOA_H 1

#	include "macros.h"
#	include "struct.h"

JSTR_INTERNAL_BEGIN_DECLS
#	include <limits.h>
#	include <stdlib.h>
#	include <string.h>
JSTR_INTERNAL_END_DECLS

#	ifdef JSTR_IMPLEMENTATION
#		undef JSTR_IMPLEMENTATION
#		include "builder.h"
#		include "replace.h"
#		define JSTR_IMPLEMENTATION 1
#	endif

#	define R JSTR_RESTRICT

JSTR_INTERNAL_BEGIN_DECLS

/**
 * @brief Render a single digit @p d as a lowercase alphanumeric character.
 *
 * @param d Digit value in the range [0, base-1] with base <= 36.
 * @return The character '0'-'9' for values 0-9, or 'a'-'z' for values 10-35.
 * @note This is an internal helper; @p d is assumed to be < 36.
 */
/**
 * @brief jstr_internal_itoa_digit: render one base-N digit.
 *
 * @details Returns '0' through '9' for values below 10 and 'a' through 'z'
 *   for values 10 through 35 by adding the appropriate character offset to d.
 *
 * @pre d is less than 36 so the result is a lowercase alphanumeric character.
 * @param d Digit value in the range [0, base-1] with base <= 36.
 * @return The character representing d: '0'-'9' for 0-9 or 'a'-'z' for 10-35.
 * @post No caller-owned object or global state is modified.
 * @par Side Effects:
 *   None; the helper reads only its scalar input.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_internal_itoa_digit
 * @note Values 36 and above are outside the helper's accepted domain and
 *   would produce characters past 'z'.
 */
JSTR_FUNC
static char
jstr_internal_itoa_digit(unsigned long long d) JSTR_NOEXCEPT
{
	return (char)((d < 10) ? '0' + (int)d : 'a' + (int)d - 10);
}

/**
 * @brief Upper bound on the number of digits needed to render a value of type
 *        @c T in @p base, including thousand-separator slots when @p is_thousep
 *        is non-zero.
 *
 * @param T         Integer type.
 * @param name      Suffix used to name the generated helper.
 * @param is_thousep Non-zero to add one separator slot per three digits.
 *
 * @note @p number is unused; it is accepted so call sites can pass the value
 *       through unchanged. @p base must be in [2, 36]. The result is a
 *       conservative upper bound computed from the bit width of @c T:
 *       @c digits_max = bits / floor_log2(base) + 1.
 */
#	define JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(T, name, is_thousep)                                       \
		JSTR_FUNC                                                                                         \
		static size_t jstr_internal_itoa_countudigits_##name(T number, unsigned int base)                 \
		JSTR_NOEXCEPT                                                                                     \
		{                                                                                                 \
			size_t bits = (size_t)sizeof(T) * (size_t)CHAR_BIT;                                       \
			size_t l2;                                                                                \
			size_t dmax;                                                                              \
			(void)number;                                                                             \
			switch (base) {                                                                           \
			case 2: l2 = 1; break;                                                                    \
			case 8: l2 = 3; break;                                                                    \
			case 10: l2 = 3; break;                                                                   \
			case 16: l2 = 4; break;                                                                   \
			default:                                                                                  \
				l2 = 0;                                                                           \
				while ((((size_t)1 << (l2 + 1)) <= (size_t)base) && (l2 < bits)) ++l2;            \
				if (jstr_unlikely(l2 == 0)) l2 = 1;                                               \
				break;                                                                            \
			}                                                                                         \
			dmax = bits / l2 + 1;                                                                     \
			return dmax + (is_thousep ? dmax / 3 : 0);                                                \
		}

JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(unsigned int, utoa, 0)
JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(unsigned long, ultoa, 0)
JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(unsigned long long, ulltoa, 0)

JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(unsigned int, utoa_thousep, 1)
JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(unsigned long, ultoa_thousep, 1)
JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS(unsigned long long, ulltoa_thousep, 1)

#	undef JSTR_INTERNAL_DEFINE_ITOA_COUNTUDIGITS

/**
 * @brief Render an unsigned long long as a NUL-terminated string.
 *
 * Writes the representation of @p number in @p base into @p buf and NUL-
 * terminates it. No bounds checking is performed; @p buf must have room for
 * at least the number of digits plus one (see jstr_internal_itoa_countudigits_ulltoa).
 *
 * @param number Value to render.
 * @param buf    Destination buffer; must be non-NULL and writable.
 * @param base   Numeric base in [2, 36].
 * @return Pointer to the terminating NUL byte at the end of the written string.
 *
 * @note Digits above 9 are lowercase ('a'-'z'). @p buf must not be NULL.
 */
JSTR_FUNC
JSTR_ATTR_RETURNS_NONNULL
char *
jstr_ulltoa_p(unsigned long long number, char *R buf, unsigned int base) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		define LOOP_BASE(base)                                          \
			do                                                        \
				*buf++ = jstr_internal_itoa_digit(number % base); \
			while ((number /= base) != 0);                            \
			break
	char *start = buf;
	switch (base) {
	case 10:
		if (number <= 9) {
			*buf = number + '0';
			*(buf + 1) = '\0';
			return buf + 1;
		}
		LOOP_BASE(10);
	case 16: LOOP_BASE(16);
	case 2: LOOP_BASE(2);
	case 8: LOOP_BASE(8);
	default: LOOP_BASE(base);
	}
	char *end = buf;
	*buf-- = '\0';
	int c;
	for (; start < buf;) {
		c = *start;
		*start++ = *buf;
		*buf-- = c;
	}
	return (char *)end;
#		undef LOOP_BASE
}
#	else
;
#	endif

/**
 * @brief Render a signed long long as a NUL-terminated string.
 *
 * Negative values are prefixed with '-'. Otherwise behaves like
 * jstr_ulltoa_p().
 *
 * @param number Value to render.
 * @param buf    Destination buffer; must be non-NULL and writable.
 * @param base   Numeric base in [2, 36].
 * @return Pointer to the terminating NUL byte at the end of the written string.
 *
 * @note @p buf must not be NULL.
 */
JSTR_FUNC
JSTR_ATTR_RETURNS_NONNULL
char *
jstr_lltoa_p(long long number, char *R buf, unsigned int base) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (number < 0) {
		number = (long long)-(unsigned long long)number;
		*buf++ = '-';
	}
	return jstr_ulltoa_p((unsigned long long)number, buf, base);
}
#	else
;
#	endif

#	define JSTR_INTERNAL_ULLTOA(type, name, u)                                         \
		/** @brief Render a value of type @c type as a NUL-terminated string.      \
		 *  @param number Value to render.                                         \
		 *  @param buf    Destination buffer; must be non-NULL.                   \
		 *  @param base   Numeric base in [2, 36].                                \
		 *  @return Pointer to the terminating NUL byte.                          \
		 *  @note Delegates to jstr_ulltoa_p/jstr_lltoa_p. @p buf must not be NULL. */ \
		JSTR_FUNC                                                                   \
		JSTR_ATTR_RETURNS_NONNULL                                                   \
		static char *jstr_##name##_p(type number, char *R buf, unsigned int base)   \
		JSTR_NOEXCEPT                                                               \
		{                                                                           \
			return jstr_##u##lltoa_p(number, buf, base);                        \
		}

JSTR_INTERNAL_ULLTOA(unsigned long, ultoa, u)
JSTR_INTERNAL_ULLTOA(unsigned int, utoa, u)
JSTR_INTERNAL_ULLTOA(long, ltoa, )
JSTR_INTERNAL_ULLTOA(int, itoa, )

#	undef JSTR_INTERNAL_ULLTOA

/**
 * @brief Render an unsigned long long with thousand separators.
 *
 * Like jstr_ulltoa_p() but inserts @p separator between groups of three
 * digits (base 10). Values <= 999 take the fast path with no separators.
 *
 * @param number    Value to render.
 * @param buf       Destination buffer; must be non-NULL and writable.
 * @param base      Numeric base in [2, 36].
 * @param separator Character inserted as the group separator.
 * @return Pointer to the terminating NUL byte at the end of the written string.
 *
 * @note @p buf must not be NULL.
 */
JSTR_FUNC
JSTR_ATTR_RETURNS_NONNULL
char *
jstr_ulltoa_thousep_p(unsigned long long number, char *R buf, unsigned int base, char separator) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		define CONV(base)                                        \
			c = (int)jstr_internal_itoa_digit(number % base); \
			loop = number /= base;                            \
			break
	if (number <= 999)
		return jstr_ulltoa_p(number, buf, base);
	char *start = buf;
	int n = 0;
	int c;
	for (unsigned long long loop;;) {
		switch (base) {
		case 10: CONV(10);
		case 16: CONV(16);
		case 2: CONV(2);
		case 8: CONV(8);
		default: CONV(base);
		}
		if (++n != 3) {
			*buf++ = c;
			if (loop == 0)
				break;
		} else {
			*buf++ = c;
			if (loop == 0)
				break;
			*buf++ = separator;
			n = 0;
		}
	}
	const char *end = buf;
	*buf-- = '\0';
	while (start < buf) {
		c = *start;
		*start++ = *buf;
		*buf-- = c;
	}
	return (char *)end;
#		undef CONV
}
#	else
;
#	endif

/**
 * @brief Render a signed long long with thousand separators.
 *
 * Negative values are prefixed with '-'. Otherwise behaves like
 * jstr_ulltoa_thousep_p().
 *
 * @param number    Value to render.
 * @param buf       Destination buffer; must be non-NULL and writable.
 * @param base      Numeric base in [2, 36].
 * @param separator Character inserted as the group separator.
 * @return Pointer to the terminating NUL byte at the end of the written string.
 *
 * @note @p buf must not be NULL.
 */
JSTR_FUNC
char *
jstr_lltoa_thousep_p(long long number, char *R buf, unsigned int base, char separator) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (number < 0) {
		number = (long long)-(unsigned long long)number;
		*buf++ = '-';
	}
	return jstr_ulltoa_thousep_p((unsigned long long)number, buf, base, separator);
}
#	else
;
#	endif

#	define JSTR_INTERNAL_ULLTOA_SEP(type, name, u)                                                             \
		/** @brief Render a value of type @c type with thousand separators.                           \
		 *  @param number    Value to render.                                                         \
		 *  @param buf       Destination buffer; must be non-NULL.                                    \
		 *  @param base      Numeric base in [2, 36].                                                \
		 *  @param separator Character inserted as the group separator.                              \
		 *  @return Pointer to the terminating NUL byte.                                             \
		 *  @note Delegates to jstr_ulltoa_thousep_p/jstr_lltoa_thousep_p. @p buf must not be NULL. */ \
		JSTR_FUNC                                                                                           \
		JSTR_ATTR_RETURNS_NONNULL                                                                           \
		static char *jstr_##name##_thousep_p(type number, char *R buf, unsigned int base, char separator)   \
		JSTR_NOEXCEPT                                                                                       \
		{                                                                                                   \
			return jstr_##u##lltoa_thousep_p(number, buf, base, separator);                             \
		}

JSTR_INTERNAL_ULLTOA_SEP(unsigned long, ultoa, u)
JSTR_INTERNAL_ULLTOA_SEP(unsigned int, utoa, u)
JSTR_INTERNAL_ULLTOA_SEP(long, ltoa, )
JSTR_INTERNAL_ULLTOA_SEP(int, itoa, )

#	undef JSTR_INTERNAL_ULLTOA_SEP

#	ifdef JSTR_IMPLEMENTATION
#		define JSTR_INTERNAL_itoa_chk_base(base)                          \
			do {                                                        \
				if (jstr_unlikely((base) < 2 || (base) > 36))       \
					JSTR_RETURN_ERR(JSTR_RET_ERR);              \
			} while (0)
#		define JSTR_INTERNAL_DEFINE_UTOA_SAFE(T, name)                                                                         \
			/** @brief Append the base-@p base representation of @p number to *@p s, updating *@p sz. @param s Non-NULL pointer to a (possibly NULL) buffer pointer. @param sz Non-NULL pointer to the current size. @param cap Non-NULL pointer to the capacity. @param number Value to render. @param base Numeric base in [2,36]; invalid bases yield JSTR_RET_ERR. @return JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation or base error. @note All pointer parameters must be non-NULL. */ \
			JSTR_FUNC                                                                                                       \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT   \
			{                                                                                                               \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                      \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##name(number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                            \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base), *s);                                           \
				return JSTR_RET_SUCC;                                                                                   \
			}
#	else
#		define JSTR_INTERNAL_DEFINE_UTOA_SAFE(T, name) \
			/** @brief Append the base-@p base representation of @p number to *@p s, updating *@p sz. @param s Non-NULL pointer to a (possibly NULL) buffer pointer. @param sz Non-NULL pointer to the current size. @param cap Non-NULL pointer to the capacity. @param number Value to render. @param base Numeric base in [2,36]; invalid bases yield JSTR_RET_ERR. @return JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation or base error. @note All pointer parameters must be non-NULL. */ \
			JSTR_FUNC                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT;
#	endif

JSTR_INTERNAL_DEFINE_UTOA_SAFE(unsigned int, utoa)
JSTR_INTERNAL_DEFINE_UTOA_SAFE(unsigned long, ultoa)
JSTR_INTERNAL_DEFINE_UTOA_SAFE(unsigned long long, ulltoa)

#	undef JSTR_INTERNAL_DEFINE_UTOA_SAFE

#	ifdef JSTR_IMPLEMENTATION
#		define JSTR_INTERNAL_DEFINE_ITOA_SAFE(T, name, func_name)                                                                                                                      \
			/** @brief Append the base-@p base representation of signed @p number to *@p s, updating *@p sz (negative values prefixed with '-'). @param s Non-NULL pointer to a (possibly NULL) buffer pointer. @param sz Non-NULL pointer to the current size. @param cap Non-NULL pointer to the capacity. @param number Value to render. @param base Numeric base in [2,36]; invalid bases yield JSTR_RET_ERR. @return JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation or base error. @note All pointer parameters must be non-NULL. */ \
			JSTR_FUNC                                                                                                                                                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT                                                    \
			{                                                                                                                                                                       \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                                                              \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##func_name((number < 0) ? ((unsigned T)0 - (unsigned T)number) : (unsigned T)number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                                                    \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base), *s);                                                                                                   \
				return JSTR_RET_SUCC;                                                                                                                                           \
			}
#	else
#		define JSTR_INTERNAL_DEFINE_ITOA_SAFE(T, name, func_name) \
			/** @brief Append the base-@p base representation of signed @p number to *@p s, updating *@p sz (negative values prefixed with '-'). @param s Non-NULL pointer to a (possibly NULL) buffer pointer. @param sz Non-NULL pointer to the current size. @param cap Non-NULL pointer to the capacity. @param number Value to render. @param base Numeric base in [2,36]; invalid bases yield JSTR_RET_ERR. @return JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation or base error. @note All pointer parameters must be non-NULL. */ \
			JSTR_FUNC                                          \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base) JSTR_NOEXCEPT;
#	endif

JSTR_INTERNAL_DEFINE_ITOA_SAFE(int, itoa, utoa)
JSTR_INTERNAL_DEFINE_ITOA_SAFE(long, ltoa, ultoa)
JSTR_INTERNAL_DEFINE_ITOA_SAFE(long long, lltoa, ulltoa)

#	undef JSTR_INTERNAL_DEFINE_ITOA_SAFE

#	ifdef JSTR_IMPLEMENTATION
#		define JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(T, name)                                                                                      \
			/** @brief Append the base-@p base representation of @p number with thousand separators to *@p s. @param s Non-NULL pointer to a (possibly NULL) buffer pointer. @param sz Non-NULL pointer to current size. @param cap Non-NULL pointer to capacity. @param number Value to render. @param base Numeric base in [2,36]. @param separator Group separator char. @return JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation or base error. @note All pointer parameters must be non-NULL. */ \
			JSTR_FUNC                                                                                                                            \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT \
			{                                                                                                                                    \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                           \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##name(number, base) + 1)))                      \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                 \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base, separator), *s);                                                     \
				return JSTR_RET_SUCC;                                                                                                        \
			}
#	else
#		define JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(T, name) \
			/** @brief Append the base-@p base representation of @p number with thousand separators to *@p s. @param s Non-NULL pointer to a (possibly NULL) buffer pointer. @param sz Non-NULL pointer to current size. @param cap Non-NULL pointer to capacity. @param number Value to render. @param base Numeric base in [2,36]. @param separator Group separator char. @return JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation or base error. @note All pointer parameters must be non-NULL. */ \
			JSTR_FUNC                                       \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT;
#	endif

JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(unsigned int, utoa_thousep)
JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(unsigned long, ultoa_thousep)
JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE(unsigned long long, ulltoa_thousep)

#	undef JSTR_INTERNAL_DEFINE_UTOA_THOUSEP_SAFE

#	ifdef JSTR_IMPLEMENTATION
#		define JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(T, name, func_name)                                                                                                              \
			/** @brief Append the base-@p base representation of signed @p number with thousand separators to *@p s. @param s Non-NULL pointer to a (possibly NULL) buffer pointer. @param sz Non-NULL pointer to the current size. @param cap Non-NULL pointer to the capacity. @param number Value to render. @param base Numeric base in [2,36]. @param separator Group separator char. @return JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation or base error. @note All pointer parameters must be non-NULL. */ \
			JSTR_FUNC                                                                                                                                                               \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT                                    \
			{                                                                                                                                                                       \
				JSTR_INTERNAL_itoa_chk_base(base);                                                                                                                              \
				if (jstr_chk(jstr_reserve(s, sz, cap, *sz + jstr_internal_itoa_countudigits_##func_name((number < 0) ? ((unsigned T)0 - (unsigned T)number) : (unsigned T)number, base) + 1))) \
					JSTR_RETURN_ERR(JSTR_RET_ERR);                                                                                                                                    \
				*sz = JSTR_DIFF(jstr_##name##_p(number, *s + *sz, base, separator), *s);                                                                                        \
				return JSTR_RET_SUCC;                                                                                                                                           \
			}
#	else
#		define JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(T, name, func_name) \
			/** @brief Append the base-@p base representation of signed @p number with thousand separators to *@p s. @param s Non-NULL pointer to a (possibly NULL) buffer pointer. @param sz Non-NULL pointer to the current size. @param cap Non-NULL pointer to the capacity. @param number Value to render. @param base Numeric base in [2,36]. @param separator Group separator char. @return JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation or base error. @note All pointer parameters must be non-NULL. */ \
			JSTR_FUNC                                                  \
			jstr_ret_ty jstr_##name(char *R *R s, size_t *R sz, size_t *R cap, T number, unsigned int base, char separator) JSTR_NOEXCEPT;
#	endif

JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(int, itoa_thousep, utoa_thousep)
JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(long, ltoa_thousep, ultoa_thousep)
JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE(long long, lltoa_thousep, ulltoa_thousep)

#	undef JSTR_INTERNAL_DEFINE_ITOA_THOUSEP_SAFE
#	undef JSTR_INTERNAL_itoa_chk_base

#	ifdef JSTR_IMPLEMENTATION
#		define JSTR_INTERNAL_DEFINE_ATOU(T, func_name)                                   \
			/** @brief Parse an unsigned integer of @p sz bytes from @p s (base 10). @param s Non-NULL pointer to the input bytes. @param sz Number of bytes to parse. @return The parsed unsigned value (0 if @p sz is 0). @note @p s must not be NULL; embedded NULs are not handled specially. */ \
			JSTR_FUNC                                                                 \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT \
			{                                                                         \
				if (jstr_unlikely(sz == 0))                                       \
					return 0;                                                 \
				T n = (T)(*s++ - '0');                                            \
				while (--sz)                                                      \
					n = (n * 10) + (T)(*s++ - '0');                           \
				return n;                                                         \
			}
#	else
#		define JSTR_INTERNAL_DEFINE_ATOU(T, func_name) \
			/** @brief Parse an unsigned integer of @p sz bytes from @p s (base 10). @param s Non-NULL pointer to the input bytes. @param sz Number of bytes to parse. @return The parsed unsigned value (0 if @p sz is 0). @note @p s must not be NULL; embedded NULs are not handled specially. */ \
			JSTR_FUNC                               \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT;
#	endif

JSTR_INTERNAL_DEFINE_ATOU(unsigned int, atou)
JSTR_INTERNAL_DEFINE_ATOU(unsigned long, atoul)
JSTR_INTERNAL_DEFINE_ATOU(unsigned long long, atoull)

#	undef JSTR_INTERNAL_DEFINE_ATOU

#	ifdef JSTR_IMPLEMENTATION
#		define JSTR_INTERNAL_DEFINE_ATOI(T, U, func_name)                                \
			/** @brief Parse a signed integer of @p sz bytes from @p s (base 10, optional leading '-'). @param s Non-NULL pointer to the input bytes. @param sz Number of bytes to parse. @return The parsed signed value (0 if @p sz is 0, or if @p sz is 1 and the sole byte is '-'). @note @p s must not be NULL. */ \
			JSTR_FUNC                                                                 \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT \
			{                                                                         \
				if (jstr_unlikely(sz == 0))                                       \
					return 0;                                                 \
				U n;                                                              \
				int neg = 0;                                                      \
				if (*s == '-') {                                                  \
					if (jstr_unlikely(sz == 1))                               \
						return 0;                                         \
					neg = 1;                                                  \
					--sz;                                                     \
					++s;                                                      \
				}                                                                 \
				n = (U)(*s++ - '0');                                            \
				while (--sz)                                                      \
					n = (n * 10u) + (U)(*s++ - '0');                          \
				return neg ? (T)(0u - n) : (T)n;                                  \
			}
#	else
#		define JSTR_INTERNAL_DEFINE_ATOI(T, U, func_name) \
			/** @brief Parse a signed integer of @p sz bytes from @p s (base 10, optional leading '-'). @param s Non-NULL pointer to the input bytes. @param sz Number of bytes to parse. @return The parsed signed value (0 if @p sz is 0, or if @p sz is 1 and the sole byte is '-'). @note @p s must not be NULL. */ \
			JSTR_FUNC                               \
			T jstr_##func_name##_len(const char *R s, size_t sz) JSTR_NOEXCEPT;
#	endif

JSTR_INTERNAL_DEFINE_ATOI(int, unsigned int, atoi)
JSTR_INTERNAL_DEFINE_ATOI(long, unsigned long, atol)
JSTR_INTERNAL_DEFINE_ATOI(long long, unsigned long long, atoll)

#	undef JSTR_INTERNAL_DEFINE_ATOI

JSTR_INTERNAL_END_DECLS

#	undef R

#endif /* JSTR_ITOA_H */
