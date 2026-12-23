/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#ifndef JSTR_REPLACE_H
#	define JSTR_REPLACE_H 1

#	include "macros.h"
#	include "struct.h"

JSTR_INTERNAL_BEGIN_DECLS
#	include <stdlib.h>
#	include <string.h>
JSTR_INTERNAL_END_DECLS

#	ifdef JSTR_IMPLEMENTATION
#		undef JSTR_IMPLEMENTATION
#		include "builder.h"
#		include "ctype.h"
#		include "macros.h"
#		include "stdstring.h"
#		include "string.h"
#		include "internal/inplace.h"
#		define JSTR_IMPLEMENTATION 1
#	endif

#	define R JSTR_RESTRICT

JSTR_INTERNAL_BEGIN_DECLS

/**
 * @brief Insert SRC into DST[AT].
 * @details Return value: ptr to '\0' in S. Assume that S have enough space for SRC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. s is
 *       NUL-terminated with no embedded NULs and sz is its current length. at <= sz, and the caller must
 *       ensure capacity for sz - at + src_len + 1 bytes. src is NUL-terminated with length src_len. The
 *       JSTR_ATTR_ACCESS annotation marks src/src_len as read-only.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] at byte offset within *s where operation occurs
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @post s is edited in place: memmove shifts the tail at s+at right by src_len and memcpy writes src at
 *        s+at, preserving the trailing NUL. sz and src_len are by value and are not written; the function
 *        returns void. With src_len == 0 no bytes are copied.
 * @par Side Effects:
 *   Only the caller buffer s is written, by an in-place memmove and memcpy from the
 *   caller-supplied read-only src; no allocation, bounds checking, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer and ensure no alias of s
 *   is read during the shift.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 * @warning Caller must ensure the destination buffer has sufficient capacity;
 *         no allocation or bounds checking is performed.
 */
JSTR_ATTR_ACCESS((__read_only__, 4, 5))
JSTR_FUNC_VOID
void
jstr_insert_unsafe(char *R s, size_t sz, size_t at, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	JSTR_ASSERT_DEBUG(at <= sz, "insert unsafe: at is past end.");
	memmove(s + at + src_len, s + at, sz - at + 1);
	memcpy(s + at, src, src_len);
}
#	else
;
#	endif

/**
 * @brief Insert SRC into DST[AT].
 * @details Return JSTR_RET_ERR on malloc error. Otherwise, JSTR_RET_SUCC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       src is NUL-terminated with length src_len. at <= *sz.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] at byte offset within *s where operation occurs
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure or when at > *sz.
 * @post On success src is inserted at at in *s, *sz is increased by src_len, *cap is updated if
 *        jstr_reserve reallocates, and JSTR_RET_SUCC is returned. On allocation failure jstr_reserve
 *        fails before any edit, so *s and *sz are unchanged and JSTR_RET_ERR is returned. When at > *sz
 *        nothing is written and JSTR_RET_ERR is returned.
 * @par Side Effects:
 *   jstr_reserve may reallocate *s and update *cap; jstr_insert_unsafe then edits the buffer in
 *   place with memmove and memcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_insert_len(char *R *R s, size_t *R sz, size_t *R cap, size_t at, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(at > *sz))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(*sz, src_len) || JSTR_SIZE_ADD_OVERFLOWS(*sz + src_len, 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	const size_t old_sz = *sz;
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz + src_len + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	jstr_insert_unsafe(*s, *sz, at, src, src_len);
	*sz += src_len;
	JSTR_ASSERT_DEBUG(*sz == old_sz + src_len, "insert_len: size not advanced by src_len.");
	JSTR_ASSERT_DEBUG((*s)[*sz] == '\0', "insert_len: missing NUL terminator.");
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

/**
 * @brief Replace RPLC in S with FIND.
 * @details Return value: ptr to RPLC in S + RPLCLEN. NULL on error.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       rplc is NUL-terminated with length rplc_len. at + find_len <= *sz, and find_len is the length of
 *       the existing byte run at at that is replaced.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] at byte offset within *s where operation occurs
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @param[in] find_len number of bytes in find
 * @return char * Pointer to the replacement within *s on success, NULL on allocation failure.
 * @post On success the run [at, at+find_len) of *s is replaced with rplc: jstr_strmove_len shifts the
 *        tail, *sz is adjusted by rplc_len - find_len, *cap is updated if reallocated, and the return is
 *        the byte just past the copied rplc (the new end of the replacement). With rplc_len == find_len
 *        only the copy occurs. NULL is returned on allocation failure, before any edit, with *s and *sz
 *        unchanged.
 * @par Side Effects:
 *   jstr_reserve may reallocate *s and update *cap; the tail is shifted in place with
 *   jstr_strmove_len and rplc is written with jstr_mempcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
char *
jstr_rplcat_len(char *R *R s, size_t *R sz, size_t *R cap, size_t at, const char *R rplc, size_t rplc_len, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	size_t old_len = *sz;
	JSTR_ASSERT_DEBUG(at <= old_len, "rplcat: at is past end.");
	JSTR_ASSERT_DEBUG(find_len <= old_len - at, "rplcat: match is past end.");
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(old_len, rplc_len) || find_len > old_len + rplc_len))
		JSTR_RETURN_ERR_P(NULL);
	const size_t new_len = old_len + rplc_len - find_len;
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(new_len, 1)))
		JSTR_RETURN_ERR_P(NULL);
	if (jstr_chk(jstr_reserve(s, sz, cap, new_len + 1)))
		JSTR_RETURN_ERR_P(NULL);
	char *buffer = *s;
	if (jstr_likely(rplc_len != find_len))
		jstr_strmove_len(buffer + at + rplc_len, buffer + at + find_len, old_len - (at + find_len));
	*sz = new_len;
	JSTR_ASSERT_DEBUG(*sz == new_len, "rplcat: size not updated to new length.");
	JSTR_ASSERT_DEBUG((*s)[*sz] == '\0', "rplcat: missing NUL terminator.");
	return (char *)jstr_mempcpy(buffer + at, rplc, rplc_len);
}
#	else
;
#	endif

/**
 * @brief Insert SRC after C in DST.
 * @details Return JSTR_RET_ERR on malloc error. Otherwise, JSTR_RET_SUCC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       src is NUL-terminated with length src_len. c is matched as an unsigned char by memchr within the
 *       first *sz bytes.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] c character to match/replace/remove
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure.
 * @post When c occurs, src is inserted after its first occurrence by jstr_insert_len: *s is edited, *sz
 *        grows by src_len, *cap is updated as needed, and that function's JSTR_RET_SUCC/JSTR_RET_ERR
 *        status is returned. With no occurrence, *s, *sz, and *cap are unchanged and JSTR_RET_SUCC is
 *        returned.
 * @par Side Effects:
 *   jstr_memmem-style matching via memchr only reads *s; on a match jstr_insert_len calls
 *   jstr_reserve (possible realloc of *s, *cap update) and edits in place with memmove/memcpy; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_insertafterchr_len(char *R *R s, size_t *R sz, size_t *R cap, int c, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const char *p = (char *)memchr(*s, c, *sz);
	if (p != NULL)
		return jstr_insert_len(s, sz, cap, JSTR_DIFF(p, *s) + 1, src, src_len);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

/**
 * @brief Insert SRC after all C in DST.
 * @details Return JSTR_RET_ERR on malloc error. Otherwise, JSTR_RET_SUCC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       src is NUL-terminated with length src_len. c is compared as an unsigned char by memchr/memrchr.
 *       src_len == 0 or *sz == 0 is a no-op returning JSTR_RET_SUCC with no writes.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] c character to match/replace/remove
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure.
 * @post On success every occurrence of c has src inserted after it: *s is rebuilt back-to-front with
 *        memrchr, memmove, and memcpy, *sz becomes the old length plus cnt*src_len, a NUL is stored at
 *        the new *sz, *cap is updated on reallocation, and JSTR_RET_SUCC is returned. With src_len == 0,
 *        *sz == 0, or cnt == 0 nothing is written and JSTR_RET_SUCC is returned. Allocation failure in
 *        jstr_reservealways precedes the rebuild, leaves *s and *sz unchanged, and returns JSTR_RET_ERR.
 * @par Side Effects:
 *   Pass 1 counts matches with memchr; jstr_reservealways may reallocate *s and update *cap; pass
 *   2 uses jstr_memrchr, memmove, and memcpy to rebuild the buffer back-to-front and stores the
 *   terminating NUL directly; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reservealways invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_insertafterallchr_len(char *R *R s, size_t *R sz, size_t *R cap, int c, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(src_len == 0 || *sz == 0))
		return JSTR_RET_SUCC;
	/* Pass 1: count matches so the buffer can be grown exactly once. */
	size_t cnt = 0;
	for (const char *p = *s; (p = (const char *)memchr(p, c, (size_t)JSTR_DIFF(*s + *sz, p))) != NULL; ++cnt, ++p) {}
	if (jstr_unlikely(cnt == 0))
		return JSTR_RET_SUCC;
	if (jstr_unlikely(JSTR_SIZE_MUL_OVERFLOWS(cnt, src_len) || JSTR_SIZE_ADD_OVERFLOWS(*sz, cnt * src_len)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	const size_t new_sz = *sz + cnt * src_len;
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(new_sz, 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_reservealways(s, sz, cap, new_sz + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	char *R S = *s;
	const size_t old_sz = *sz;
	/* Pass 2: rebuild back-to-front. Reads always happen below writes,
	 * so every byte of the original data is consumed before overwritten. */
	size_t rd = old_sz;
	size_t wr = new_sz;
	while (rd != 0) {
		const char *m = (const char *)jstr_memrchr(S, c, rd);
		if (m == NULL)
			break;
		const size_t pos = (size_t)JSTR_DIFF(m, S);
		const size_t seg = rd - (pos + 1);
		if (seg != 0)
			memmove(S + wr - seg, m + 1, seg);
		wr -= seg;
		memcpy(S + wr - src_len, src, src_len);
		wr -= src_len;
		S
			[--wr] = *m;
		rd = pos;
	}
	JSTR_ASSERT_DEBUG(wr == rd, "insertafterallchr: rebuild cursors diverged.");
	*sz = new_sz;
	S
		[new_sz] = '\0';
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

/**
 * @brief Insert SRC after end of NE in DST.
 * @details Return JSTR_RET_ERR on malloc error. Otherwise, JSTR_RET_SUCC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. src is NUL-terminated with length src_len. find_len ==
 *       1 delegates to jstr_insertafterchr_len and find_len == 0 is a no-op returning JSTR_RET_SUCC.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure.
 * @post On a match (including the find_len == 1 path) src is inserted after the first find by
 *        jstr_insert_len: *s is edited, *sz grows by src_len, *cap is updated as needed, and its status
 *        is returned. With find_len == 0 or no match nothing is written and JSTR_RET_SUCC is returned.
 * @par Side Effects:
 *   jstr_memmem reads *s; on a match jstr_insert_len calls jstr_reserve (possible realloc of *s,
 *   *cap update) and edits in place with memmove/memcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_insertafter_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (find_len == 1)
		return jstr_insertafterchr_len(s, sz, cap, *find, src, src_len);
	if (jstr_unlikely(find_len == 0))
		return JSTR_RET_SUCC;
	const char *p = (char *)jstr_memmem(*s, *sz, find, find_len);
	if (p != NULL)
		return jstr_insert_len(s, sz, cap, JSTR_DIFF(p, *s) + find_len, src, src_len);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

/**
 * @brief Insert SRC after all end of NE in DST.
 * @details Return JSTR_RET_ERR on malloc error. Otherwise, JSTR_RET_SUCC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. src is NUL-terminated with length src_len. find_len ==
 *       1 delegates to jstr_insertafterallchr_len and find_len == 0 is a no-op returning JSTR_RET_SUCC. The
 *       matcher t is compiled internally with jstr_memmem_comp; callers do not supply it.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure.
 * @post On success src is inserted after every non-overlapping find: *s is rebuilt back-to-front, *sz
 *        becomes the old length plus cnt*src_len, a NUL is stored at the new *sz, *cap is updated on
 *        reallocation, and JSTR_RET_SUCC is returned. With find_len == 0 or cnt == 0 nothing is written
 *        and JSTR_RET_SUCC is returned. Allocation failure in jstr_reservealways or in
 *        malloc(cnt*sizeof(size_t)) occurs before the rebuild, leaves *s and *sz unchanged, and returns
 *        JSTR_RET_ERR.
 * @par Side Effects:
 *   Counting uses jstr_memmem_comp/jstr_memmem_exec read-only; jstr_reservealways may reallocate
 *   *s and update *cap; one malloc(cnt*sizeof(size_t)) records match offsets and is released with
 *   free(offs) after the back-to-front memmove/memcpy rebuild; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reservealways invalidates other aliases of *s. Not
 *   async-signal-safe (malloc and free).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_insertafterall_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (find_len == 1)
		return jstr_insertafterallchr_len(s, sz, cap, *find, src, src_len);
	if (jstr_unlikely(find_len == 0))
		return JSTR_RET_SUCC;
	jstr_twoway_ty t;
	jstr_memmem_comp(&t, find, find_len);
	size_t cnt = 0;
	for (const char *p = *s;
	     (p = (const char *)jstr_memmem_exec(&t, p, (size_t)JSTR_DIFF(*s + *sz, p), find, find_len)) != NULL;
	     ++cnt)
		p += find_len;
	if (jstr_unlikely(cnt == 0))
		return JSTR_RET_SUCC;
	if (jstr_unlikely(JSTR_SIZE_MUL_OVERFLOWS(cnt, src_len) || JSTR_SIZE_ADD_OVERFLOWS(*sz, cnt * src_len)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_unlikely(JSTR_SIZE_MUL_OVERFLOWS(cnt, sizeof(size_t))))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	const size_t new_sz = *sz + cnt * src_len;
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(new_sz, 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (jstr_chk(jstr_reservealways(s, sz, cap, new_sz + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	char *R S = *s;
	const size_t old_sz = *sz;
	/* Record match offsets (one malloc), then rebuild back-to-front:
	 * reads always happen below writes. */
	size_t *const offs = (size_t *)malloc(cnt * sizeof(size_t));
	if (jstr_nullchk(offs))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	{
		size_t k = 0;
		const char *p = S;
		while ((p = (const char *)jstr_memmem_exec(&t, p, (size_t)JSTR_DIFF(S + old_sz, p), find, find_len)) != NULL) {
			offs[k++] = (size_t)JSTR_DIFF(p, S);
			p += find_len;
		}
	}
	size_t rd = old_sz;
	size_t wr = new_sz;
	for (size_t i = cnt; i-- > 0;) {
		const size_t pos = offs[i];
		const size_t seg = rd - (pos + find_len);
		if (seg != 0)
			memmove(S + wr - seg, S + pos + find_len, seg);
		wr -= seg;
		memcpy(S + wr - src_len, src, src_len);
		wr -= src_len;
		memmove(S + wr - find_len, S + pos, find_len);
		wr -= find_len;
		rd = pos;
	}
	free(offs);
	JSTR_ASSERT_DEBUG(wr == rd, "insertafterall: rebuild cursors diverged.");
	*sz = new_sz;
	S
		[new_sz] = '\0';
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

/**
 * @brief Replace first group of REJECT in S with RPLC.
 * @details Return value: Characters replaced.
 * @pre s and reject are non-NULL and remain valid for the call duration. s is NUL-terminated with no
 *       embedded NULs; reject is a NUL-terminated set; rplc is the replacement byte. Scanning stops at the
 *       first NUL, so no length parameter is involved.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] reject NUL-terminated set of rejected characters
 * @param[in] rplc replacement bytes
 * @return size_t Number of characters replaced (0 if none).
 * @post The first run of reject bytes following the first non-reject byte is overwritten in s with rplc
 *        via memset; the return is the count of bytes changed, or 0 when s is empty or no such run
 *        exists. No length out-parameter is written.
 * @par Side Effects:
 *   Only the caller buffer named in @param is modified; no length/capacity out-parameter,
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rplcspn(char *R s, const char *R reject, char rplc) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_likely(*s) && (*(s += strcspn(s, reject)))) {
		const size_t changed = strspn(s, reject);
		memset(s, rplc, changed);
		return changed;
	}
	return 0;
}
#	else
;
#	endif

/**
 * @brief Replace all REJECT in S with RPLC from START_IDX.
 * @details Return value: Characters replaced. SZ is only used to save the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. start_idx >= *sz is a no-op returning 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] reject NUL-terminated set of rejected characters
 * @param[in] rplc replacement bytes
 * @return size_t Number of characters replaced (0 if none).
 * @post Every reject run at or after start_idx is overwritten in place with rplc via jstr_stpset_len;
 *        *sz is set to JSTR_DIFF(p, s), the end-of-scan offset (the unchanged string length), and the
 *        return is the total count of replaced bytes. On the start_idx >= *sz no-op nothing is written
 *        and 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rplcallspn_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject, char rplc) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	char *p = s + start_idx;
	size_t changed = 0;
	size_t i;
	while (*p && (*(p += strcspn(p, reject)))) {
		i = strspn(p, reject);
		changed += i;
		p = jstr_stpset_len(p, rplc, i);
	}
	*sz = JSTR_DIFF(p, s);
	return changed;
}
#	else
;
#	endif

/**
 * @brief Replace all REJECT in S with RPLC.
 * @details Return value: Characters replaced. SZ is only used to save the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. This wrapper always starts at offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] reject NUL-terminated set of rejected characters
 * @param[in] rplc replacement bytes
 * @return size_t Number of characters replaced (0 if none).
 * @post Equivalent to jstr_rplcallspn_from(s, sz, 0, reject, rplc): all reject runs are overwritten with
 *        rplc, *sz is recomputed as the end-of-scan offset, and the count of replaced bytes is returned;
 *        0 with no writes when no run exists.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rplcallspn(char *R s, size_t *R sz, const char *R reject, char rplc) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcallspn_from(s, sz, 0, reject, rplc);
}
#	else
;
#	endif

/**
 * @brief Remove all REJECT in S with RPLC from START_IDX.
 * @details Return value: Characters replaced. SZ is updated to the new length.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. start_idx >= *sz is a no-op returning 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] reject NUL-terminated set of rejected characters
 * @return size_t Number of characters removed (0 if none).
 * @post The first reject run at or after start_idx is removed with jstr_stpmove_len, shifting the tail
 *        left; *sz is set to JSTR_DIFF(p, s), the new shorter length, and the return is the count of
 *        removed bytes. With no reject run or on the start_idx >= *sz no-op, no bytes move, *sz is
 *        recomputed as the end offset, and 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmspn_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	char *p = s + start_idx;
	size_t changed = 0;
	if (jstr_likely(*p) && (*(p += strcspn(p, reject)))) {
		changed = strspn(p, reject);
		p = jstr_stpmove_len(p, p + changed, (size_t)JSTR_DIFF(s + *sz, p) - changed);
	}
	*sz = JSTR_DIFF(p, s);
	return changed;
}
#	else
;
#	endif

/**
 * @brief Remove all REJECT in S with RPLC
 * @details Return value: Characters replaced. SZ is only used to save the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. This wrapper always starts at offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] reject NUL-terminated set of rejected characters
 * @return size_t Number of characters removed (0 if none).
 * @post Equivalent to jstr_rmspn_from(s, sz, 0, reject): the first reject run is removed via
 *        jstr_stpmove_len, *sz is updated to the new length, and the removed-byte count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmspn(char *R s, size_t *R sz, const char *R reject) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmspn_from(s, sz, 0, reject);
}
#	else
;
#	endif

/**
 * @brief Remove all REJECT in S with RPLC from START_IDX.
 * @details Return value: Characters replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. start_idx >= *sz is a no-op returning 0. This _len wrapper forwards
 *       directly to jstr_rmspn_from.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] reject NUL-terminated set of rejected characters
 * @return size_t Number of characters removed (0 if none).
 * @post Identical to jstr_rmspn_from: *s has the first reject run removed via jstr_stpmove_len, *sz
 *        becomes the new shorter length, and the removed-byte count is returned; 0 with no writes on the
 *        no-op.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmspn_len_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmspn_from(s, sz, start_idx, reject);
}
#	else
;
#	endif

/**
 * @brief Remove all REJECT in S with RPLC
 * @details Return value: Characters replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. This wrapper always starts at offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] reject NUL-terminated set of rejected characters
 * @return size_t Number of characters removed (0 if none).
 * @post Equivalent to jstr_rmspn_len_from(s, sz, 0, reject): the first reject run is removed via
 *        jstr_stpmove_len, *sz becomes the new length, and the removed-byte count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmspn_len(char *R s, size_t *R sz, const char *R reject) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmspn_len_from(s, sz, 0, reject);
}
#	else
;
#	endif

/**
 * @brief Remove all REJECT in S with RPLC from START_IDX.
 * @details Return value: Characters replaced. SZ is only used to save the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. start_idx >= *sz is a no-op returning 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] reject NUL-terminated set of rejected characters
 * @return size_t Number of characters removed (0 if none).
 * @post All reject runs at or after start_idx are removed with the stack-only in-place iterator
 *        (jstr_internal_inplace_stage/commit/finalize); on completion *s is compacted, *sz is the new
 *        shorter length, and the return is the total removed-byte count. With no reject run or on the
 *        no-op nothing is written and 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmallspn_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	jstr_internal_inplace_it_ty it;
	size_t find_len;
	jstr_internal_inplace_init(&it, s, sz, start_idx, (size_t)-1, JSTR_INPLACE_ZERO_NOOP);
	if (!jstr_internal_inplace_scan_reject(&it, reject, &find_len))
		return 0;
	do {
		jstr_internal_inplace_stage(&it, it.src_e, find_len);
	} while (jstr_internal_inplace_commit_consumed(&it, NULL, 0, find_len) && jstr_internal_inplace_scan_reject(&it, reject, &find_len));
	return jstr_internal_inplace_finalize(&it);
}
#	else
;
#	endif

/**
 * @brief Remove all REJECT in S with RPLC.
 * @details Return value: Characters replaced. SZ is only used to save the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. This wrapper always starts at offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] reject NUL-terminated set of rejected characters
 * @return size_t Number of characters removed (0 if none).
 * @post Equivalent to jstr_rmallspn_from(s, sz, 0, reject): every reject run is removed via the in-place
 *        iterator, *sz becomes the new length, and the removed-byte count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmallspn(char *R s, size_t *R sz, const char *R reject) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmallspn_from(s, sz, 0, reject);
}
#	else
;
#	endif

/**
 * @brief Remove N Cs in S from START_IDX.
 * @details Return value: Number of Cs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. start_idx >= *sz is a
 *       no-op returning 0. n == 0 is a no-op returning 0. c is compared as an unsigned char by memchr
 *       within the first *sz bytes.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] c character to match/replace/remove
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of occurrences removed (0 if none).
 * @post Up to n occurrences of c at or after start_idx are removed with the in-place iterator; on
 *        completion *s is compacted, *sz is the new shorter length, and the return is the number of
 *        removed occurrences (0 on a no-op or when no c is found).
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmnchr_len_from(char *R s, size_t *R sz, size_t start_idx, int c, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	jstr_internal_inplace_it_ty it;
	size_t find_len;
	jstr_internal_inplace_init(&it, s, sz, start_idx, n, JSTR_INPLACE_ZERO_NOOP);
	if (jstr_unlikely(n == 0) || jstr_unlikely(*it.src_e == '\0') || !jstr_internal_inplace_scan_memchr(&it, c, &find_len))
		return 0;
	do {
		jstr_internal_inplace_stage(&it, it.src_e, find_len);
	} while (jstr_internal_inplace_commit_consumed(&it, NULL, 0, 1) && jstr_internal_inplace_scan_memchr(&it, c, &find_len));
	return jstr_internal_inplace_finalize(&it);
}
#	else
;
#	endif

/**
 * @brief Remove N Cs in S.
 * @details Return value: Number of Cs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. n == 0 is a no-op
 *       returning 0. This wrapper always starts at offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] c character to match/replace/remove
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_len_from(s, sz, 0, c, n): up to n c bytes are removed via the in-place
 *        iterator, *sz becomes the new length, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmnchr_len(char *R s, size_t *R sz, int c, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len_from(s, sz, 0, c, n);
}
#	else
;
#	endif

/**
 * @brief Remove all C in S from START_IDX.
 * @details Return value: ptr to '\0' in S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. c is compared as an
 *       unsigned char by memchr; this variant removes all occurrences (n is effectively (size_t)-1).
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] c character to match/replace/remove
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_len_from(s, sz, 0, c, (size_t)-1): every c byte is removed via the
 *        in-place iterator, *sz becomes the new shorter length, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmallchr_len_from(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len_from(s, sz, 0, c, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Remove all C in S.
 * @details Return value: ptr to '\0' in S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. c is compared as an
 *       unsigned char; this variant removes all occurrences.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] c character to match/replace/remove
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_len(s, sz, c, (size_t)-1): every c byte is removed, *sz becomes the
 *        new length, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmallchr_len(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len(s, sz, c, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Remove N C in S from START_IDX.
 * @details Return value: Cs replaced. SZ is only used to save the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. start_idx >= *sz is a
 *       no-op returning 0. n == 0 is a no-op returning 0. c is matched by jstr_strchrnul, so scanning stops
 *       at the terminating NUL; embedded NULs are not supported.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] c character to match/replace/remove
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of occurrences removed (0 if none).
 * @post Up to n occurrences of c at or after start_idx are removed with the in-place iterator; *s is
 *        compacted, *sz becomes the new shorter length, and the return is the removal count (0 on a no-op
 *        or no match).
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmnchr_from(char *R s, size_t *R sz, size_t start_idx, int c, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	jstr_internal_inplace_it_ty it;
	size_t find_len;
	jstr_internal_inplace_init(&it, s, sz, start_idx, n, JSTR_INPLACE_ZERO_NOOP);
	if (jstr_unlikely(n == 0) || jstr_unlikely(*it.src_e == '\0') || !jstr_internal_inplace_scan_strchrnul(&it, c, &find_len))
		return 0;
	do {
		jstr_internal_inplace_stage(&it, it.src_e, find_len);
	} while (jstr_internal_inplace_commit_consumed(&it, NULL, 0, 1) && jstr_internal_inplace_scan_strchrnul(&it, c, &find_len));
	return jstr_internal_inplace_finalize(&it);
}
#	else
;
#	endif

/**
 * @brief Remove all C in S.
 * @details Return value: Cs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. n == 0 is a no-op
 *       returning 0. This wrapper always starts at offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] c character to match/replace/remove
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_from(s, sz, 0, c, n): up to n c bytes are removed via the in-place
 *        iterator, *sz becomes the new length, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmnchr(char *R s, size_t *R sz, int c, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_from(s, sz, 0, c, n);
}
#	else
;
#	endif

/**
 * @brief Remove all C in S.
 * @details Return value: Cs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. start_idx >= *sz is a
 *       no-op returning 0. This variant removes all occurrences of c.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] c character to match/replace/remove
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_from(s, sz, start_idx, c, (size_t)-1): every c byte from start_idx
 *        onward is removed, *sz becomes the new length, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmallchr_from(char *R s, size_t *R sz, size_t start_idx, int c) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_from(s, sz, start_idx, c, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Remove all C in S.
 * @details Return value: Cs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. This variant removes
 *       all occurrences of c.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] c character to match/replace/remove
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmallchr_from(s, sz, 0, c): every c byte is removed, *sz becomes the new
 *        length, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmallchr(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmallchr_from(s, sz, 0, c);
}
#	else
;
#	endif

/**
 * @brief Remove first C in S from START_IDX.
 * @details Return value: Cs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. start_idx >= *sz is a
 *       no-op returning 0. This wrapper delegates with n == 1.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] c character to match/replace/remove
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_len_from(s, sz, start_idx, c, 1): at most the first c byte from
 *        start_idx is removed, *sz is updated to the new length, and the return is 1 or 0.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmchr_len_from(char *R s, size_t *R sz, size_t start_idx, int c) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len_from(s, sz, start_idx, c, 1);
}
#	else
;
#	endif

/**
 * @brief Remove first C in S.
 * @details Return value: Cs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. This wrapper
 *       delegates with n == 1 from offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] c character to match/replace/remove
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_len_from(s, sz, 0, c, 1): at most the first c byte is removed, *sz is
 *        updated, and 1 or 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmchr_len(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_len_from(s, sz, 0, c, 1);
}
#	else
;
#	endif

/**
 * @brief Remove first C in S from START_IDX.
 * @details Return value: Cs replaced. SZ is only used to save the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. start_idx >= *sz is a
 *       no-op returning 0. This wrapper delegates with n == 1.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] c character to match/replace/remove
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_from(s, sz, start_idx, c, 1): at most the first c byte from start_idx
 *        is removed via jstr_strchrnul and the in-place iterator, *sz is updated, and 1 or 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmchr_from(char *R s, size_t *R sz, size_t start_idx, int c) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_from(s, sz, start_idx, c, 1);
}
#	else
;
#	endif

/**
 * @brief Remove first C in S.
 * @details Return value: Cs replaced. SZ is only used to save the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. This wrapper
 *       delegates with n == 1 from offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] c character to match/replace/remove
 * @return size_t Number of occurrences removed (0 if none).
 * @post Equivalent to jstr_rmnchr_from(s, sz, 0, c, 1): at most the first c byte is removed, *sz is
 *        updated, and 1 or 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmchr(char *R s, size_t *R sz, int c) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmnchr_from(s, sz, 0, c, 1);
}
#	else
;
#	endif

/**
 * @brief Remove chars in REJECT in S.
 * @details Return value: chars replaced. SZ is only used to store the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. start_idx >= *sz is a no-op returning 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] reject NUL-terminated set of rejected characters
 * @return size_t Number of characters removed (0 if none).
 * @post Each reject byte at or after start_idx is removed one at a time with the in-place iterator; only
 *        when at least one byte was removed does jstr_internal_inplace_finalize compact *s and write the
 *        new *sz. The return is the removal count, 0 on the no-op or when no reject byte is found.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_stripspn_from(char *R s, size_t *R sz, size_t start_idx, const char *R reject) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	jstr_internal_inplace_it_ty it;
	size_t find_len;
	jstr_internal_inplace_init(&it, s, sz, start_idx, (size_t)-1, JSTR_INPLACE_ZERO_NOOP);
	if (!jstr_internal_inplace_scan_reject(&it, reject, &find_len))
		return 0;
	do {
		jstr_internal_inplace_stage(&it, it.src_e, 1);
	} while (jstr_internal_inplace_commit_consumed(&it, NULL, 0, 1) && jstr_internal_inplace_scan_reject(&it, reject, &find_len));
	if (it.changed)
		jstr_internal_inplace_finalize(&it);
	return it.changed;
}
#	else
;
#	endif

/**
 * @brief Remove chars in REJECT in S.
 * @details Return value: chars replaced. SZ is only used to store the length of S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. reject is a
 *       NUL-terminated character set. This wrapper always starts at offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] reject NUL-terminated set of rejected characters
 * @return size_t Number of characters removed (0 if none).
 * @post Equivalent to jstr_stripspn_from(s, sz, 0, reject): every reject byte is removed via the
 *        in-place iterator, *sz is updated only if anything changed, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_stripspn(char *R s, size_t *R sz, const char *R reject) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_stripspn_from(s, sz, 0, reject);
}
#	else
;
#	endif

/**
 * @brief Remove first HS in S.
 * @details Return value: ptr to '\0' in S.
 * @pre s is non-NULL, NUL-terminated with no embedded NULs, and sz is its current length (passed by
 *       value). at + find_len <= sz is required; no bounds check is performed. The caller must ensure the
 *       range [at, at+find_len) lies within the NUL-terminated data.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] at byte offset within *s where operation occurs
 * @param[in] find_len number of bytes in find
 * @return char * Pointer to the terminating NUL of the result (non-NULL).
 * @post jstr_strmove_len shifts the tail from s+at+find_len down to s+at, removing find_len bytes and
 *        preserving the NUL terminator; the return is s + sz - find_len, a pointer to the new terminating
 *        NUL. sz is by value, so no length out-parameter is written.
 * @par Side Effects:
 *   Only the caller buffer named in @param is modified; no length/capacity out-parameter,
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_RET_NONNULL
char *
jstr_rmat_len_p(char *s, size_t sz, size_t at, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	jstr_strmove_len(s + at, s + at + find_len, JSTR_DIFF(s + sz, s + at + find_len));
	return s + sz - find_len;
}
#	else
;
#	endif

/**
 * @brief Remove first HS in S from START_IDX.
 * @details Return value: ptr to '\0' in S. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. t is non-NULL and precompiled with jstr_memmem_comp for
 *       find/find_len. find_len == 0 is a no-op returning 0.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @return int 1 if a match was removed, 0 if not found.
 * @post On a match at or after start_idx, jstr_rmat_len_p removes find_len bytes in place and *sz is set
 *        to the new shorter length; 1 is returned. With find_len == 0 or no match nothing is written and
 *        0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rm_len_from_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(find_len == 0))
		return 0;
	char *p = (char *)jstr_memmem_exec(t, s + start_idx, *sz - start_idx, find, find_len);
	if (p == NULL)
		return 0;
	*sz = JSTR_DIFF(jstr_rmat_len_p(s, *sz, JSTR_DIFF(p, s), find_len), s);
	return 1;
}
#	else
;
#	endif

/**
 * @brief Remove first HS in S.
 * @details Return value: ptr to '\0' in S. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. t is non-NULL and precompiled with jstr_memmem_comp for
 *       find/find_len. find_len == 0 is a no-op returning 0. This wrapper always starts at offset 0.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @return int 1 if a match was removed, 0 if not found.
 * @post Equivalent to jstr_rm_len_from_exec(t, s, sz, 0, find, find_len): on a match the bytes are
 *        removed in place, *sz is updated, and 1 is returned; otherwise 0 with no writes.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rm_len_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rm_len_from_exec(t, s, sz, 0, find, find_len);
}
#	else
;
#	endif

/**
 * @brief Remove first HS in S from START_IDX.
 * @details Return value: ptr to '\0' in S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. find_len == 0 is a no-op returning 0. t is not supplied; it is
 *       compiled with jstr_memmem_comp from find/find_len before delegating to jstr_rm_len_from_exec.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @return int 1 if a match was removed, 0 if not found.
 * @post Same as jstr_rm_len_from_exec: on a match find_len bytes are removed in place, *sz becomes the
 *        new length, and 1 is returned; with no match or find_len == 0 nothing is written and 0 is
 *        returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rm_len_from(char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	jstr_twoway_ty t;
	jstr_memmem_comp(&t, find, find_len);
	return jstr_rm_len_from_exec(&t, s, sz, start_idx, find, find_len);
}
#	else
;
#	endif

/**
 * @brief Remove first HS in S.
 * @details Return value: ptr to '\0' in S.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. find_len == 0 is a no-op returning 0. This wrapper always
 *       starts at offset 0 and compiles its matcher internally.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @return int 1 if a match was removed, 0 if not found.
 * @post Equivalent to jstr_rm_len_from(s, sz, 0, find, find_len): on a match bytes are removed in place,
 *        *sz is updated, and 1 is returned; otherwise 0 with no writes.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rm_len(char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rm_len_from(s, sz, 0, find, find_len);
}
#	else
;
#	endif

/**
 * @brief Replace all SEARCH in REPLACE.
 * @pre s is non-NULL, NUL-terminated, and has no embedded NULs; find and rplc are bytes. Scanning stops at
 *       the first NUL, so no length parameter is involved.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] find needle bytes to search for
 * @param[in] rplc replacement bytes
 * @post Every find byte in s is overwritten with rplc in place by the strchr loop; the function returns
 *        void and writes no length out-parameter. When find does not occur, s is unchanged.
 * @par Side Effects:
 *   Only the caller buffer named in @param is modified; no length/capacity out-parameter,
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
void
jstr_rplcallchr(char *s, char find, char rplc) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	for (; (s = strchr(s, find)); *s++ = rplc) {}
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in REPLACE.
 * @details Return value: number of FINDs replaced.
 * @pre s is non-NULL, NUL-terminated with no embedded NULs, and sz is its length (by value); memchr bounds
 *       the search to [s, s+sz). n == 0 is a no-op returning 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] rplc replacement bytes
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of occurrences replaced (0 if none).
 * @post Up to n find bytes in the first sz bytes are overwritten with rplc in place; the return is the
 *        count of bytes changed (0 on a no-op or no match). No length out-parameter is written.
 * @par Side Effects:
 *   Only the caller buffer named in @param is modified; no length/capacity out-parameter,
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rplcnchr_len(char *s, size_t sz, char find, char rplc, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const char *end = s + sz;
	size_t changed = 0;
	for (; n-- && (s = (char *)memchr(s, find, JSTR_DIFF(end, s))); *s++ = rplc, ++changed) {}
	return changed;
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in REPLACE.
 * @details Return value: number of FINDs replaced.
 * @pre s is non-NULL, NUL-terminated with no embedded NULs; strchr bounds the search at the first NUL. n
 *       == 0 is a no-op returning 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] find needle bytes to search for
 * @param[in] rplc replacement bytes
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of occurrences replaced (0 if none).
 * @post Up to n find bytes are overwritten with rplc in place by the strchr loop; the return is the
 *        count of bytes changed (0 on a no-op or no match). No length out-parameter is written.
 * @par Side Effects:
 *   Only the caller buffer named in @param is modified; no length/capacity out-parameter,
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rplcnchr(char *s, char find, char rplc, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	size_t changed = 0;
	for (; n-- && (s = strchr(s, find)); *s++ = rplc, ++changed) {}
	return changed;
}
#	else
;
#	endif

/**
 * @brief Replace all SEARCH in REPLACE.
 * @pre s is non-NULL, NUL-terminated with no embedded NULs, and sz is its length (by value); memchr bounds
 *       the search to [s, s+sz).
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] rplc replacement bytes
 * @post Every find byte in the first sz bytes is overwritten with rplc in place; the function returns
 *        void and writes no length out-parameter.
 * @par Side Effects:
 *   Only the caller buffer named in @param is modified; no length/capacity out-parameter,
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
void
jstr_rplcallchr_len(char *s, size_t sz, char find, char rplc) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const char *end = s + sz;
	for (; (s = (char *)memchr(s, find, JSTR_DIFF(end, s))); *s++ = rplc) {}
}
#	else
;
#	endif

/**
 * @brief Replace last SEARCH in S with REPLACE.
 * @details Return value: number of number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. start_idx >= *sz is a no-op returning 0. find_len == 0 cannot
 *       match with jstr_strrstr_len.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @return int 1 if a match was removed, 0 if not found.
 * @post On a match, the last find at or after start_idx is removed via jstr_rmat_len_p, *sz is set to
 *        the new shorter length, and 1 is returned. With no match or on the no-op, *s and *sz are
 *        unchanged and 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rmlast_len_from(char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	const char *p = jstr_strrstr_len(s + start_idx, *sz - start_idx, find, find_len);
	if (p) {
		*sz = JSTR_DIFF(jstr_rmat_len_p(s, *sz, JSTR_DIFF(p, s), find_len), s);
		return 1;
	}
	return 0;
}
#	else
;
#	endif

/**
 * @brief Replace last SEARCH in S with REPLACE.
 * @details Return value: number of number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. This wrapper always starts at offset 0.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @return int 1 if a match was removed, 0 if not found.
 * @post Equivalent to jstr_rmlast_len_from(s, sz, 0, find, find_len): the last match is removed in
 *        place, *sz is updated, and 1 or 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rmlast_len(char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmlast_len_from(s, sz, 0, find, find_len);
}
#	else
;
#	endif

/**
 * @brief Replace last SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return int 1 if replaced, 0 if no match, -1 on allocation failure.
 * @post On a match, the last find is replaced by rplc through jstr_rplcat_len: *s is edited in place
 *        (possibly after reallocation), *sz is adjusted by rplc_len - find_len, *cap is updated on
 *        reallocation, and 1 is returned. With no match nothing is written and 0 is returned. Allocation
 *        failure in jstr_rplcat_len occurs before the edit and returns -1 with *s, *sz, and *cap
 *        unchanged.
 * @par Side Effects:
 *   On a match jstr_rplcat_len calls jstr_reserve (possible realloc of *s and *cap update) and
 *   edits in place with jstr_strmove_len and jstr_mempcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rplclast_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const char *p = jstr_strrstr_len(*s, *sz, find, find_len);
	if (p) {
		if (jstr_nullchk(jstr_rplcat_len(s, sz, cap, JSTR_DIFF(p, *s), rplc, rplc_len, find_len)))
			JSTR_RETURN_ERR(-1);
		return 1;
	}
	return 0;
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE from START_IDX.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. t is non-NULL and precompiled with jstr_memmem_comp for
 *       find/find_len. start_idx >= *sz is a no-op returning 0. n == 0 is a no-op returning 0. find_len ==
 *       0 is a no-op returning 0. find_len == 1 delegates to jstr_rmnchr_len_from.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of matches removed (0 if none).
 * @post Up to n non-overlapping occurrences of find from start_idx are removed with the in-place
 *        iterator; on completion *s is compacted, *sz is the new shorter length, and the return is the
 *        removal count. On any no-op or when no match exists nothing is written and 0 is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmn_len_from_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	if (find_len == 1)
		return jstr_rmnchr_len_from(s, sz, start_idx, *find, n);
	if (jstr_unlikely(find_len == 0))
		return 0;
	jstr_internal_inplace_it_ty it;
	size_t match_len;
	jstr_internal_inplace_init(&it, s, sz, start_idx, n, JSTR_INPLACE_ZERO_NOOP);
	if (jstr_unlikely(n == 0) || !jstr_internal_inplace_scan_memmem(&it, t, find, find_len, &match_len))
		return 0;
	do {
		jstr_internal_inplace_stage(&it, it.src_e, match_len);
	} while (jstr_internal_inplace_commit_consumed(&it, NULL, 0, 1) && jstr_internal_inplace_scan_memmem(&it, t, find, find_len, &match_len));
	return jstr_internal_inplace_finalize(&it);
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. t is non-NULL and precompiled with jstr_memmem_comp for
 *       find/find_len. n == 0 is a no-op returning 0. find_len == 0 is a no-op returning 0. This wrapper
 *       always starts at offset 0.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of matches removed (0 if none).
 * @post Equivalent to jstr_rmn_len_from_exec(t, s, sz, 0, find, find_len, n): up to n matches are
 *        removed in place, *sz is updated, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmn_len_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, const char *R find, size_t find_len, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmn_len_from_exec(t, s, sz, 0, find, find_len, n);
}
#	else
;
#	endif

/**
 * @brief Replace all SEARCH in S.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. t is non-NULL and precompiled with jstr_memmem_comp for
 *       find/find_len. find_len == 0 is a no-op returning 0. This variant delegates with n == (size_t)-1.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @return size_t Number of matches removed (0 if none).
 * @post Equivalent to jstr_rmn_len_exec(t, s, sz, find, find_len, (size_t)-1): all matches are removed
 *        in place, *sz becomes the new length, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmall_len_exec(const jstr_twoway_ty *R t, char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmn_len_exec(t, s, sz, find, find_len, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE from START_IDX.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. n == 0 is a no-op returning 0. find_len == 0 is a no-op
 *       returning 0. t is not supplied; it is compiled with jstr_memmem_comp from find/find_len before
 *       delegating to jstr_rmn_len_from_exec.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of matches removed (0 if none).
 * @post Same as jstr_rmn_len_from_exec: up to n matches are removed in place, *sz becomes the new
 *        length, and the removal count is returned; 0 with no writes on a no-op.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmn_len_from(char *R s, size_t *R sz, size_t start_idx, const char *R find, size_t find_len, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	jstr_twoway_ty t;
	jstr_memmem_comp(&t, find, find_len);
	return jstr_rmn_len_from_exec(&t, s, sz, start_idx, find, find_len, n);
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. n == 0 is a no-op returning 0. find_len == 0 is a no-op
 *       returning 0. This wrapper always starts at offset 0 and compiles its matcher internally.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of matches removed (0 if none).
 * @post Equivalent to jstr_rmn_len_from(s, sz, 0, find, find_len, n): up to n matches are removed in
 *        place, *sz is updated, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmn_len(char *R s, size_t *R sz, const char *R find, size_t find_len, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmn_len_from(s, sz, 0, find, find_len, n);
}
#	else
;
#	endif

/**
 * @brief Replace all SEARCH in S.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *sz
 *       holds the current length of the NUL-terminated s, which has no embedded NULs. find is
 *       NUL-terminated with length find_len. find_len == 0 is a no-op returning 0. This variant delegates
 *       with n == (size_t)-1.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @return size_t Number of matches removed (0 if none).
 * @post Equivalent to jstr_rmn_len(s, sz, find, find_len, (size_t)-1): all matches are removed in place,
 *        *sz becomes the new length, and the removal count is returned.
 * @par Side Effects:
 *   Only the caller buffer and the length/capacity out-params named in @param are modified; no
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length out-param named in @param. Callers must serialize concurrent access to a shared buffer
 *   or sz.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
size_t
jstr_rmall_len(char *R s, size_t *R sz, const char *R find, size_t find_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rmn_len(s, sz, find, find_len, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Replace first SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. t is
 *       non-NULL and precompiled with jstr_memmem_comp for find/find_len. start_idx >= *sz is a no-op
 *       returning 0. find_len == 0 is a no-op returning 0.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return int 1 if replaced, 0 if no match, -1 on allocation failure.
 * @post On a match at or after start_idx, jstr_rplcat_len replaces find with rplc: *s is edited in
 *        place, *sz is adjusted by rplc_len - find_len, *cap is updated if reallocated, and 1 is
 *        returned. On a no-op or no match nothing is written and 0 is returned. Allocation failure
 *        returns -1 with *s, *sz, and *cap unchanged.
 * @par Side Effects:
 *   On a match jstr_rplcat_len calls jstr_reserve (possible realloc of *s, *cap update), shifts
 *   the tail with jstr_strmove_len, and writes rplc with jstr_mempcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
int
jstr_rplc_len_from_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	if (jstr_unlikely(find_len == 0))
		return 0;
	char *p = (char *)jstr_memmem_exec(t, *s + start_idx, *sz - start_idx, find, find_len);
	if (p == NULL)
		return 0;
	if (jstr_nullchk(jstr_rplcat_len(s, sz, cap, JSTR_DIFF(p, *s), rplc, rplc_len, find_len)))
		return -1;
	return 1;
}
#	else
;
#	endif

/**
 * @brief Replace first SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. t is
 *       non-NULL and precompiled with jstr_memmem_comp for find/find_len. find_len == 0 is a no-op
 *       returning 0. This wrapper always starts at offset 0.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return int 1 if replaced, 0 if no match, -1 on allocation failure.
 * @post Equivalent to jstr_rplc_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len): on a
 *        match the replacement is made, *sz and *cap are updated as needed, 1 is returned; otherwise 0,
 *        or -1 on allocation failure.
 * @par Side Effects:
 *   On a match jstr_rplcat_len calls jstr_reserve (possible realloc of *s, *cap update), shifts
 *   the tail with jstr_strmove_len, and writes rplc with jstr_mempcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
int
jstr_rplc_len_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplc_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len);
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE from S + START_IDX.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp. The current implementation is O(n).
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. t is
 *       non-NULL and precompiled with jstr_memmem_comp for find/find_len. start_idx >= *sz is a no-op
 *       returning 0. n == 0 is a no-op returning 0. find_len == 0 is a no-op returning 0. n == 1 delegates
 *       to jstr_rplc_len_from_exec; find_len == 1 with rplc_len == 1 delegates to jstr_rplcnchr_len;
 *       rplc_len == 0 delegates to jstr_rmn_len_from_exec.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of matches replaced (0 if none), or (size_t)-1 on allocation failure.
 * @post On success up to n non-overlapping occurrences of find are replaced by rplc: *s is edited in
 *        place (possibly after reallocation), *sz is adjusted by changed*(rplc_len - find_len), *cap is
 *        updated if reallocated, and the return is the replacement count. With a no-op, no match, or n ==
 *        0 nothing is written and 0 is returned. Allocation failure in jstr_rplcat_len or jstr_reserve
 *        happens before the final rebuild and returns (size_t)-1 with the original *s and *sz still
 *        valid.
 * @par Side Effects:
 *   Search uses jstr_memmem_exec read-only; small and equal-length paths use
 *   jstr_internal_inplace_stage/commit/finalize and jstr_rplcnchr_len with in-place memmove; the
 *   growing path calls jstr_reserve (reallocating *s and updating *cap), memmove,
 *   jstr_stpmove_len, jstr_internal_inplace_rebase and commit_ov; the single-match path calls
 *   jstr_rplcat_len (its own jstr_reserve, jstr_strmove_len, and jstr_mempcpy); no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
size_t
jstr_rplcn_len_from_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(start_idx >= *sz))
		return 0;
	if (n == 1)
		return (size_t)jstr_rplc_len_from_exec(t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len);
	if (jstr_unlikely(n == 0))
		return 0;
	if (jstr_unlikely(rplc_len == 0))
		return jstr_rmn_len_from_exec(t, *s, sz, start_idx, find, find_len, n);
	if (find_len == 1) {
		if (rplc_len == 1)
			return jstr_rplcnchr_len(*s + start_idx, *sz - start_idx, *find, *rplc, n);
	} else if (jstr_unlikely(find_len == 0)) {
		return 0;
	}
	JSTR_ASSERT_DEBUG(start_idx < *sz, "rplcn: start index is not before end.");
	jstr_internal_inplace_it_ty it;
	jstr_internal_inplace_init(&it, *s, sz, start_idx, n, JSTR_INPLACE_ZERO_NOOP);
	const char *end = it.end;
	if (rplc_len <= find_len) {
		it.src_e = (char *)jstr_memmem_exec(t, it.src_e, JSTR_DIFF(end, it.src_e), find, find_len);
		if (!it.src_e)
			return 0;
		for (;;) {
			jstr_internal_inplace_stage(&it, it.src_e, find_len);
			jstr_internal_inplace_commit(&it, rplc, rplc_len);
			jstr_internal_inplace_consumed(&it, 1);
			if (!jstr_internal_inplace_has_budget(&it) || !(it.src_e = (char *)jstr_memmem_exec(t, it.src_e, JSTR_DIFF(end, it.src_e), find, find_len)))
				break;
		}
		if (rplc_len != find_len)
			jstr_internal_inplace_finalize(&it);
		return it.changed;
	}
	/* Count pass, reserve/rebase, rebuild pass. */
	char *first = (char *)jstr_memmem_exec(t, it.src_e, JSTR_DIFF(end, it.src_e), find, find_len);
	if (jstr_nullchk(first))
		return 0;
	const char *last = first;
	size_t cnt = 1;
	while (cnt < n) {
		const char *next = (const char *)jstr_memmem_exec(t, last + find_len, JSTR_DIFF(end, last + find_len), find, find_len);
		if (next == NULL)
			break;
		last = next;
		++cnt;
	}
	it.changed = cnt;
	if (it.changed == 1) {
		if (jstr_nullchk(jstr_rplcat_len(s, sz, cap, JSTR_DIFF(first, *s), rplc, rplc_len, find_len)))
			JSTR_RETURN_ERR_ZU((size_t)-1);
		return 1;
	}
	last += find_len;
	const size_t delta = rplc_len - find_len;
	if (jstr_unlikely(JSTR_SIZE_MUL_OVERFLOWS(it.changed, delta) || JSTR_SIZE_ADD_OVERFLOWS(*sz, it.changed * delta))) {
		JSTR_RETURN_ERR_ZU((size_t)-1);
	}
	const size_t new_size = *sz + it.changed * delta;
	const size_t first_len = *sz - JSTR_DIFF(first, *s);
	const size_t last_rel = JSTR_DIFF(last, first);
	const size_t end_rel = JSTR_DIFF(end, first);
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(new_size, first_len) || JSTR_SIZE_ADD_OVERFLOWS(new_size + first_len, 1))) {
		JSTR_RETURN_ERR_ZU((size_t)-1);
	}
	it.dst = first;
	it.src_e = first;
	if (jstr_internal_inplace_grow_begin(&it, s, sz, cap, new_size + first_len + 1)) {
		JSTR_RETURN_ERR_ZU((size_t)-1);
	}
	JSTR_ASSERT_DEBUG(*cap >= new_size + first_len + 1, "rplcn: capacity below required scratch size.");
	it.src = *s + new_size;
	memmove((void *)it.src, it.dst, first_len);
	last = it.src + last_rel;
	end = it.src + end_rel;
	it.end = end;
	it.n = it.changed;
	it.src_e = it.src;
	for (;;) {
		jstr_internal_inplace_stage(&it, it.src_e, find_len);
		jstr_internal_inplace_commit_ov(&it, rplc, rplc_len);
		jstr_internal_inplace_consumed(&it, 0);
		if (!jstr_internal_inplace_has_budget(&it) || !(it.src_e = (char *)jstr_memmem_exec(t, it.src_e, JSTR_DIFF(last, it.src_e), find, find_len)))
			break;
	}
	*sz = jstr_internal_inplace_finish_rebuild(&it, *s);
	JSTR_ASSERT_DEBUG(*sz == new_size, "rplcn: final size does not match counted size.");
	JSTR_ASSERT_DEBUG((*s)[*sz] == '\0', "rplcn: missing NUL terminator.");
	return it.changed;
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. t is
 *       non-NULL and precompiled with jstr_memmem_comp for find/find_len. n == 0 is a no-op returning 0.
 *       find_len == 0 is a no-op returning 0. This wrapper always starts at offset 0.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of matches replaced (0 if none), or (size_t)-1 on allocation failure.
 * @post Equivalent to jstr_rplcn_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len, n): up
 *        to n matches are replaced, *sz and *cap are updated as needed, and the count or (size_t)-1 on
 *        allocation failure is returned.
 * @par Side Effects:
 *   On a match jstr_rplcn_len_from_exec may call jstr_reserve (realloc of *s, *cap update),
 *   jstr_rplcat_len, jstr_rplcnchr_len, in-place memmove, and the internal in-place iterator; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
size_t
jstr_rplcn_len_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len, n);
}
#	else
;
#	endif

/**
 * @brief Replace all SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. t is
 *       non-NULL and precompiled with jstr_memmem_comp for find/find_len. start_idx >= *sz is a no-op
 *       returning 0. find_len == 0 is a no-op returning 0. This variant delegates with n == (size_t)-1.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return size_t Number of matches replaced (0 if none), or (size_t)-1 on allocation failure.
 * @post Equivalent to jstr_rplcn_len_from_exec(t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len,
 *        (size_t)-1): all matches are replaced, *sz and *cap are updated as needed, and the count or
 *        (size_t)-1 on allocation failure is returned.
 * @par Side Effects:
 *   On a match jstr_rplcn_len_from_exec may call jstr_reserve (realloc of *s, *cap update),
 *   jstr_rplcat_len, jstr_rplcnchr_len, in-place memmove, and the internal in-place iterator; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
size_t
jstr_rplcall_len_from_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from_exec(t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. t is
 *       non-NULL and precompiled with jstr_memmem_comp for find/find_len. find_len == 0 is a no-op
 *       returning 0. This wrapper always starts at offset 0 and delegates with n == (size_t)-1.
 * @param[in] t precompiled two-way matcher (from jstr_memmem_comp)
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return size_t Number of matches replaced (0 if none), or (size_t)-1 on allocation failure.
 * @post Equivalent to jstr_rplcn_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len,
 *        (size_t)-1): all matches are replaced, *sz and *cap are updated as needed, and the count or
 *        (size_t)-1 on allocation failure is returned.
 * @par Side Effects:
 *   On a match jstr_rplcn_len_from_exec may call jstr_reserve (realloc of *s, *cap update),
 *   jstr_rplcat_len, jstr_rplcnchr_len, in-place memmove, and the internal in-place iterator; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
size_t
jstr_rplcall_len_exec(const jstr_twoway_ty *R t, char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from_exec(t, s, sz, cap, 0, find, find_len, rplc, rplc_len, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Replace first SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced. T must be precompiled with jstr_memmem_comp.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. start_idx
 *       >= *sz is a no-op returning 0. find_len == 0 is a no-op returning 0. t is not supplied; it is
 *       compiled with jstr_memmem_comp from find/find_len before delegating to jstr_rplc_len_from_exec.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return int 1 if replaced, 0 if no match, -1 on allocation failure.
 * @post Same as jstr_rplc_len_from_exec: on a match the replacement is made, *sz and *cap are updated as
 *        needed, and 1, 0, or -1 is returned.
 * @par Side Effects:
 *   On a match jstr_rplcat_len calls jstr_reserve (possible realloc of *s, *cap update), shifts
 *   the tail with jstr_strmove_len, and writes rplc with jstr_mempcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
int
jstr_rplc_len_from(char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	jstr_twoway_ty t;
	jstr_memmem_comp(&t, find, find_len);
	return jstr_rplc_len_from_exec(&t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len);
}
#	else
;
#	endif

/**
 * @brief Replace first SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. find_len
 *       == 0 is a no-op returning 0. This wrapper always starts at offset 0 and compiles its matcher
 *       internally.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return int 1 if replaced, 0 if no match, -1 on allocation failure.
 * @post Equivalent to jstr_rplc_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len): on a match the
 *        replacement is made, *sz and *cap are updated as needed, and 1, 0, or -1 is returned.
 * @par Side Effects:
 *   On a match jstr_rplcat_len calls jstr_reserve (possible realloc of *s, *cap update), shifts
 *   the tail with jstr_strmove_len, and writes rplc with jstr_mempcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
int
jstr_rplc_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplc_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len);
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE from S + START_IDX.
 * @details Return -1 on malloc error.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. start_idx
 *       >= *sz is a no-op returning 0. n == 0 is a no-op returning 0. find_len == 0 is a no-op returning 0.
 *       t is not supplied; it is compiled with jstr_memmem_comp from find/find_len before delegating to
 *       jstr_rplcn_len_from_exec.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of matches replaced (0 if none), or (size_t)-1 on allocation failure.
 * @post Same as jstr_rplcn_len_from_exec: up to n matches are replaced, *sz and *cap are updated as
 *        needed, and the count or (size_t)-1 on allocation failure is returned.
 * @par Side Effects:
 *   On a match jstr_rplcn_len_from_exec may call jstr_reserve (realloc of *s, *cap update),
 *   jstr_rplcat_len, jstr_rplcnchr_len, in-place memmove, and the internal in-place iterator; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
size_t
jstr_rplcn_len_from(char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	jstr_twoway_ty t;
	jstr_memmem_comp(&t, find, find_len);
	return jstr_rplcn_len_from_exec(&t, s, sz, cap, start_idx, find, find_len, rplc, rplc_len, n);
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. n == 0 is
 *       a no-op returning 0. find_len == 0 is a no-op returning 0. This wrapper always starts at offset 0
 *       and compiles its matcher internally.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return size_t Number of matches replaced (0 if none), or (size_t)-1 on allocation failure.
 * @post Equivalent to jstr_rplcn_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len, n): up to n
 *        matches are replaced, *sz and *cap are updated as needed, and the count or (size_t)-1 on
 *        allocation failure is returned.
 * @par Side Effects:
 *   On a match jstr_rplcn_len_from_exec may call jstr_reserve (realloc of *s, *cap update),
 *   jstr_rplcat_len, jstr_rplcnchr_len, in-place memmove, and the internal in-place iterator; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
size_t
jstr_rplcn_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len, n);
}
#	else
;
#	endif

/**
 * @brief Replace all SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. start_idx
 *       >= *sz is a no-op returning 0. find_len == 0 is a no-op returning 0. This wrapper compiles its
 *       matcher internally and delegates with n == (size_t)-1.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] start_idx starting byte offset in *s
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return size_t Number of matches replaced (0 if none), or (size_t)-1 on allocation failure.
 * @post Equivalent to jstr_rplcn_len_from_exec with n == (size_t)-1: all matches are replaced, *sz and
 *        *cap are updated as needed, and the count or (size_t)-1 on allocation failure is returned.
 * @par Side Effects:
 *   On a match jstr_rplcn_len_from_exec may call jstr_reserve (realloc of *s, *cap update),
 *   jstr_rplcat_len, jstr_rplcnchr_len, in-place memmove, and the internal in-place iterator; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
size_t
jstr_rplcall_len_from(char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from(s, sz, cap, start_idx, find, find_len, rplc, rplc_len, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Replace N SEARCH in S with REPLACE.
 * @details Return -1 on malloc error. Otherwise, number of FINDs replaced.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. rplc is NUL-terminated with length rplc_len. find_len
 *       == 0 is a no-op returning 0. This wrapper always starts at offset 0 and delegates with n ==
 *       (size_t)-1.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] rplc replacement bytes
 * @param[in] rplc_len number of bytes in rplc
 * @return size_t Number of matches replaced (0 if none), or (size_t)-1 on allocation failure.
 * @post Equivalent to jstr_rplcn_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len, (size_t)-1):
 *        all matches are replaced, *sz and *cap are updated as needed, and the count or (size_t)-1 on
 *        allocation failure is returned.
 * @par Side Effects:
 *   On a match jstr_rplcn_len_from_exec may call jstr_reserve (realloc of *s, *cap update),
 *   jstr_rplcat_len, jstr_rplcnchr_len, in-place memmove, and the internal in-place iterator; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
size_t
jstr_rplcall_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R rplc, size_t rplc_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_rplcn_len_from(s, sz, cap, 0, find, find_len, rplc, rplc_len, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief Replace first SEARCH in REPLACE.
 * @details Return value: number of FINDs replaced.
 * @pre s is non-NULL, NUL-terminated with no embedded NULs, and sz is its length (by value); memchr bounds
 *       the search to [s, s+sz).
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] sz in/out: current length of *s in bytes (updated on success)
 * @param[in] find needle bytes to search for
 * @param[in] rplc replacement bytes
 * @return int 1 if replaced, 0 if no match, -1 on allocation failure.
 * @post The first find byte in the first sz bytes is overwritten with rplc by a direct store; the return
 *        is 1 on replacement and 0 when no find occurs. No length out-parameter is written.
 * @par Side Effects:
 *   Only the caller buffer named in @param is modified; no length/capacity out-parameter,
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rplcchr_len(char *s, size_t sz, char find, char rplc) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	s = (char *)memchr(s, find, sz);
	if (s != NULL) {
		*s = rplc;
		return 1;
	}
	return 0;
}
#	else
;
#	endif

/**
 * @brief Replace first SEARCH in REPLACE.
 * @details Return value: number of FINDs replaced.
 * @pre s is non-NULL, NUL-terminated with no embedded NULs; strchr bounds the search at the first NUL.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] find needle bytes to search for
 * @param[in] rplc replacement bytes
 * @return int 1 if replaced, 0 if no match, -1 on allocation failure.
 * @post The first find byte is overwritten with rplc by a direct store; the return is 1 on replacement
 *        and 0 when no find occurs. No length out-parameter is written.
 * @par Side Effects:
 *   Only the caller buffer named in @param is modified; no length/capacity out-parameter,
 *   allocation, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC_VOID
int
jstr_rplcchr(char *s, char find, char rplc) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	s = strchr(s, find);
	if (s != NULL) {
		*s = rplc;
		return 1;
	}
	return 0;
}
#	else
;
#	endif

/**
 * @brief Place SRC into DST[AT].
 * @details Assume that S have enough space for SRC. Return value:
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. s is
 *       NUL-terminated with no embedded NULs; at + src_len must fit within the existing capacity of s
 *       because no allocation or bounds check occurs. src is NUL-terminated with length src_len. No NUL
 *       terminator is written.
 * @param[in,out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in] at byte offset within *s where operation occurs
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @post memcpy writes src_len bytes from src at s+at; no NUL is stored, no length out-parameter exists,
 *        and the function returns void. Length bookkeeping is entirely the caller's responsibility.
 * @par Side Effects:
 *   Only the caller buffer s is written, by a single memcpy from the caller-supplied read-only
 *   src; no allocation, bounds check, I/O, or global state.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer named in
 *   @param. Callers must serialize concurrent access to a shared buffer and ensure no alias of s
 *   is read during the copy.
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 * @warning Caller must ensure the destination buffer has sufficient capacity;
 *         no allocation or bounds checking is performed.
 */
JSTR_FUNC_VOID
void
jstr_place_len_unsafe(char *R s, size_t at, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	memcpy(s + at, src, src_len);
}
#	else
;
#	endif

/**
 * @brief Place SRC into DST[AT].
 * @details Return JSTR_RET_ERR on malloc error. Otherwise, JSTR_RET_SUCC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       src is NUL-terminated with length src_len. at is a valid offset; at + src_len may exceed *sz, in
 *       which case the buffer is grown.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] at byte offset within *s where operation occurs
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure.
 * @post On success src is copied at s+at: when at + src_len > *sz, jstr_reservealways grows/reallocates
 *        *s, *cap is updated, bytes from the old *sz to at are zero-filled, *sz becomes at + src_len, and
 *        a NUL is stored there; when the range already fits, only the src copy occurs. JSTR_RET_SUCC is
 *        returned. Allocation failure in jstr_reservealways precedes all edits and returns JSTR_RET_ERR
 *        with *s, *sz, and *cap unchanged.
 * @par Side Effects:
 *   jstr_reservealways may reallocate *s and update *cap; memset zero-fills the gap when at > old
 *   *sz, a NUL is stored at the new *sz, and jstr_place_len_unsafe performs an in-place memcpy; no
 *   I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reservealways invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_place_len(char *R *R s, size_t *R sz, size_t *R cap, size_t at, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	size_t old_sz = *sz;
	char *buffer = *s;
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(at, src_len)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	const size_t new_len = at + src_len;
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(new_len, 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	if (new_len > old_sz) {
		if (jstr_chk(jstr_reservealways(s, sz, cap, new_len + 1)))
			JSTR_RETURN_ERR(JSTR_RET_ERR);
		buffer = *s;
		*sz = new_len;
		buffer[new_len] = '\0';
		if (at > old_sz)
			memset(buffer + old_sz, 0, at - old_sz);
	}
	jstr_place_len_unsafe(buffer, at, src, src_len);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

/**
 * @brief Place SRC after C in DST.
 * @details Return JSTR_RET_ERR on malloc error. Otherwise, JSTR_RET_SUCC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       src is NUL-terminated with length src_len. c is matched as an unsigned char by memchr within the
 *       first *sz bytes.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] c character to match/replace/remove
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure.
 * @post When c occurs, src is placed after it by jstr_place_len: *s may be grown/reallocated, *cap is
 *        updated as needed, *sz becomes the placement offset plus src_len if growth was required
 *        (otherwise the length is unchanged), and the status is returned. With no c nothing is written
 *        and JSTR_RET_SUCC is returned.
 * @par Side Effects:
 *   On a match jstr_place_len may call jstr_reservealways (realloc of *s, *cap update), memset for
 *   the gap, and jstr_place_len_unsafe/memcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reservealways invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_placeafterchr_len(char *R *R s, size_t *R sz, size_t *R cap, int c, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const char *p = (char *)memchr(*s, c, *sz);
	if (p != NULL)
		return jstr_place_len(s, sz, cap, JSTR_DIFF(p, *s) + 1, src, src_len);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

/**
 * @brief Place SRC after end of NE in DST.
 * @details Return JSTR_RET_ERR on malloc error. Otherwise, JSTR_RET_SUCC.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity.
 *       find is NUL-terminated with length find_len. src is NUL-terminated with length src_len. find_len ==
 *       1 delegates to jstr_placeafterchr_len and find_len == 0 is a no-op returning JSTR_RET_SUCC.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] find needle bytes to search for
 * @param[in] find_len number of bytes in find
 * @param[in] src source bytes to insert/place
 * @param[in] src_len number of bytes in src
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure.
 * @post On a match (including the find_len == 1 path) src is placed after the first find by
 *        jstr_place_len: *s may be reallocated, *cap and *sz are updated as needed, and its status is
 *        returned. With find_len == 0 or no match nothing is written and JSTR_RET_SUCC is returned.
 * @par Side Effects:
 *   jstr_memmem reads *s; on a match jstr_place_len may call jstr_reservealways (realloc of *s,
 *   *cap update), memset, and jstr_place_len_unsafe/memcpy; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reservealways invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_placeafter_len(char *R *R s, size_t *R sz, size_t *R cap, const char *R find, size_t find_len, const char *R src, size_t src_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (find_len == 1)
		return jstr_placeafterchr_len(s, sz, cap, *find, src, src_len);
	if (jstr_unlikely(find_len == 0))
		return JSTR_RET_SUCC;
	const char *p = (char *)jstr_memmem(*s, *sz, find, find_len);
	if (p != NULL)
		return jstr_place_len(s, sz, cap, JSTR_DIFF(p, *s) + find_len, src, src_len);
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

/**
 * @brief Return value:
 * @details JSTR_RET_ERR on error. JSTR_RET_SUCC otherwise.
 * @pre All pointer parameters named in @param are non-NULL and remain valid for the call duration. *s is
 *       NUL-terminated with no embedded NULs; *sz is its current length and *cap its allocated capacity. n
 *       <= 1 is a no-op returning JSTR_RET_SUCC. When *sz != 0 the caller must satisfy *sz <= (SIZE_MAX -
 *       1)/n; otherwise JSTR_RET_ERR is returned before any edit.
 * @param[out] s target string buffer (mutable; NUL-terminated unless _mem variant)
 * @param[in,out] sz in/out: current length of *s in bytes (updated on success)
 * @param[in,out] cap in/out: allocated capacity of *s (updated on realloc)
 * @param[in] n maximum number of occurrences (SIZE_MAX/-1 means all)
 * @return jstr_ret_ty JSTR_RET_SUCC on success, JSTR_RET_ERR on allocation failure.
 * @post On success with n > 1, *s is extended to n copies of its original content via
 *        jstr_repeat_len_unsafe_p, *sz becomes the resulting length, *cap is updated if jstr_reserve
 *        reallocated, and JSTR_RET_SUCC is returned. On size overflow or allocation failure JSTR_RET_ERR
 *        is returned with *s, *sz, and *cap unchanged.
 * @par Side Effects:
 *   jstr_reserve may reallocate *s and update *cap; jstr_repeat_len_unsafe_p writes the repeated
 *   bytes in place and terminates the result; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns the buffer and
 *   length/capacity objects named in @param. Callers must serialize concurrent access to a shared
 *   buffer or sz/cap. Reallocation via jstr_reserve invalidates other aliases of *s. Not
 *   async-signal-safe (malloc).
 *
 * @note Pointer arguments must be non-NULL where dereferenced; operates on NUL-terminated
 *       buffers unless a _mem variant is used. Edge cases (empty input, zero length,
 *       no match, n == 0) are no-ops unless documented otherwise.
 */
JSTR_FUNC
jstr_ret_ty
jstr_repeat_len(char *R *R s, size_t *R sz, size_t *R cap, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(n <= 1))
		return JSTR_RET_SUCC;
	if (*sz != 0 && *sz > (SIZE_MAX - 1) / n)
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	const size_t old_sz = *sz;
	if (jstr_chk(jstr_reserve(s, sz, cap, *sz * n + 1)))
		JSTR_RETURN_ERR(JSTR_RET_ERR);
	*sz = JSTR_DIFF(jstr_repeat_len_unsafe_p(*s, *sz, n), *s);
	JSTR_ASSERT_DEBUG(*sz == old_sz * n, "repeat_len: size is not n copies.");
	JSTR_ASSERT_DEBUG((*s)[*sz] == '\0', "repeat_len: missing NUL terminator.");
	return JSTR_RET_SUCC;
}
#	else
;
#	endif

JSTR_INTERNAL_END_DECLS

#	undef R

#endif /* JSTR_REPLACE_H */
