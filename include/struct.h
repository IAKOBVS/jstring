/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#ifndef JSTR_STRUCT_H
/** @brief JSTR_STRUCT_H macro. */
#	define JSTR_STRUCT_H 1

#	include "macros.h"

JSTR_INTERNAL_BEGIN_DECLS
#	include <stddef.h>
JSTR_INTERNAL_END_DECLS

#	if defined(JSTR_IMPLEMENTATION)
#		undef JSTR_IMPLEMENTATION
#		include "internal/musl/twoway.h"
/** @brief JSTR_IMPLEMENTATION macro. */
#		define JSTR_IMPLEMENTATION 1
#	else
#		include "internal/musl/twoway.h"
#	endif

/** @brief jstr_struct macro. */
#	define jstr_struct(j)  &(j)->data, &(j)->size, &(j)->capacity
/** @brief jstr_literal macro. */
#	define jstr_literal(s) (s), (sizeof(s) - 1)
/** @brief jstr_literal_init macro. */
#	define jstr_literal_init(s)    \
		{                       \
			jstr_literal(s) \
		}

JSTR_INTERNAL_BEGIN_DECLS
/** @brief jstr_ty core string type. */
typedef struct jstr_ty {
	char *data;
	size_t size;
	size_t capacity;
} jstr_ty;

/** @brief jstr_literal_ty literal string type. */
typedef struct jstr_literal_ty {
	const char *data;
	const unsigned int size;
} jstr_literal_ty;

/** @brief jstr_cat_arg_ty concatenation argument type. */
typedef struct jstr_cat_arg_ty {
	const char *ptr;
	size_t size;
} jstr_cat_arg_ty;

/** @brief jstr_twoway_ty two-way matcher state. */
typedef struct jstr_twoway_ty {
	size_t _buf[4096 / sizeof(size_t)];
} jstr_twoway_ty;

/** @brief Set two-way needle length. */
/**
 * @brief jstr_twoway_set_len: store the needle length in Two-Way state.
 *
 * @details Casts the opaque public state pointer to the internal Two-Way
 *   layout and assigns len to its needle_len field.
 *
 * @pre t points to writable Two-Way state storage.
 * @param t Two-Way state object to update.
 * @param len Needle length to store.
 * @return None.
 * @post The internal needle_len field of *t equals len; no other field is
 *   changed.
 * @par Side Effects:
 *   Writes the needle_len member through the internal struct view; no
 *   allocation or I/O.
 * @par Threading and Reentrancy:
 *   No shared state is used; the caller must serialize access to t.
 * @anchor spec_jstr_twoway_set_len
 * @note The public struct is opaque, so this helper is the supported way to
 *   set the stored length.
 */
static JSTR_ATTR_INLINE void
jstr_twoway_set_len(jstr_twoway_ty *t, size_t len)
{
	((jstr_internal_twoway_ty *)t)->needle_len = len;
}

/** @brief Get two-way needle length. */
/**
 * @brief jstr_twoway_get_len: read the stored needle length.
 *
 * @details Casts the opaque public state pointer to the internal Two-Way
 *   layout and returns its needle_len field.
 *
 * @pre t points to initialized Two-Way state storage.
 * @param t Two-Way state object to read.
 * @return The stored needle length.
 * @post No field of *t and no global state is modified.
 * @par Side Effects:
 *   None; the helper reads one field through the internal struct view.
 * @par Threading and Reentrancy:
 *   No shared state is used; safe for concurrent readers when callers do not
 *   mutate t.
 * @anchor spec_jstr_twoway_get_len
 * @note The stored value is returned verbatim; no validation of the length is
 *   performed.
 */
static JSTR_ATTR_INLINE
size_t
jstr_twoway_get_len(const jstr_twoway_ty *t)
{
	return ((jstr_internal_twoway_ty *)t)->needle_len;
}

JSTR_INTERNAL_END_DECLS

#endif /* JSTR_STRUCT_H */
