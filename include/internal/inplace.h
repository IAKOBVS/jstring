/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com>
 *
 * replace.h and regex.h. Only compiled into the library implementation. */

#ifndef JSTR_INTERNAL_INPLACE_H
#define JSTR_INTERNAL_INPLACE_H

typedef enum jstr_internal_inplace_zero_ty {
	JSTR_INPLACE_ZERO_NOOP = 0,
	JSTR_INPLACE_ZERO_ADVANCE
} jstr_internal_inplace_zero_ty;

typedef struct jstr_internal_inplace_it_ty {
	char *base;
	char *dst_base;
	char *dst;
	const char *src;
	const char *src_e;
	const char *end;
	size_t *sz;
	size_t n;
	size_t changed;
	size_t find_len;
	size_t prefix_len;
	size_t prev_end;
	int prev_zero;
	jstr_internal_inplace_zero_ty zero;
} jstr_internal_inplace_it_ty;

/**
 * @brief Initialize an in-place iterator over a caller-owned buffer.
 *
 * @details Populates every field of @p it from @p base, @p sz,
 *   @p start_idx, @p n, and @p zero. The source and destination cursors all
 *   start at base + start_idx, the scan end is base + *sz, the counters
 *   changed/find_len/prefix_len start at zero, prev_end is set to (size_t)-1
 *   (no previous match) and prev_zero is set to 1.
 *   No characters are inspected or moved.
 * @pre it is non-NULL and points to writable iterator storage.
 * @pre base points to a valid buffer of at least *sz bytes and sz is
 *   non-NULL; start_idx <= *sz so base + start_idx is in range.
 * @param it Iterator object to initialize.
 * @param base Base address of the caller-owned character buffer.
 * @param sz Pointer to the caller's current length, read to compute end.
 * @param start_idx Index at which scanning and writing begin.
 * @param n Operation-specific count stored verbatim in it->n.
 * @param zero Zero-length-match handling mode stored in it->zero.
 * @return None.
 * @post All 13 fields of *it hold their derived starting values and no caller
 *   buffer bytes have been modified.
 * @par Side Effects:
 *   Writes every field of *it: base, dst_base, dst, src, src_e, end, sz,
 *   n, changed, find_len, prefix_len, prev_end, prev_zero, and zero.
 *   Reads *sz to compute end; no caller buffer bytes are moved. No allocation,
 *   I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   No memory functions are called, so there is no memory-function-based
 *   async-signal-safety concern; it is not formally async-signal-safe.
 */
/**
 * @brief Initialize an in-place iterator over a caller-owned buffer.
 *
 * @details Populates every field of @p it from @p base, @p sz,
 *   @p start_idx, @p n, and @p zero. The source and destination cursors all
 *   start at base + start_idx, the scan end is base + *sz, the counters
 *   changed/find_len/prefix_len start at zero, prev_end is set to (size_t)-1
 *   (no previous match) and prev_zero is set to 1.
 *   No characters are inspected or moved.
 * @pre it is non-NULL and points to writable iterator storage.
 * @pre base points to a valid buffer of at least *sz bytes and sz is
 *   non-NULL; start_idx <= *sz so base + start_idx is in range.
 * @param it Iterator object to initialize.
 * @param base Base address of the caller-owned character buffer.
 * @param sz Pointer to the caller's current length, read to compute end.
 * @param start_idx Index at which scanning and writing begin.
 * @param n Operation-specific count stored verbatim in it->n.
 * @param zero Zero-length-match handling mode stored in it->zero.
 * @return None.
 * @post All 13 fields of *it hold their derived starting values and no caller
 *   buffer bytes have been modified.
 * @par Side Effects:
 *   Writes every field of *it: base, dst_base, dst, src, src_e, end, sz,
 *   n, changed, find_len, prefix_len, prev_end, prev_zero, and zero.
 *   Reads *sz to compute end; no caller buffer bytes are moved. No allocation,
 *   I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   No memory functions are called, so there is no memory-function-based
 *   async-signal-safety concern; it is not formally async-signal-safe.
 * @anchor spec_jstr_internal_inplace_init
 * @note The cursors are derived from start_idx and *sz; no source bytes are
 *   inspected.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_init(jstr_internal_inplace_it_ty *it, char *base, size_t *sz, size_t start_idx, size_t n, jstr_internal_inplace_zero_ty zero)
{
	JSTR_ASSERT_DEBUG(sz != NULL, "inplace init: sz is NULL.");
	JSTR_ASSERT_DEBUG(base != NULL || *sz == 0, "inplace init: NULL base with nonzero size.");
	JSTR_ASSERT_DEBUG(start_idx <= *sz, "inplace init: start_idx is past end.");
	it->base = base;
	it->dst_base = base;
	it->dst = base + start_idx;
	it->src = base + start_idx;
	it->src_e = base + start_idx;
	it->end = base + *sz;
	it->sz = sz;
	it->n = n;
	it->changed = 0;
	it->find_len = 0;
	it->prefix_len = 0;
	it->prev_end = (size_t)-1;
	it->prev_zero = 1;
	it->zero = zero;
}

/**
 * @brief Re-anchor cached iterator pointers after the buffer base moved.
 *
 * @details Reads the new base from it->base, which the caller must already
 *   have assigned, and rewrites src, src_e, dst, dst_base, and end by adding
 *   each cached pointer's JSTR_DIFF against @p old_base to that new base.
 *   *sz and every other iterator field are left untouched; no
 *   characters are inspected or moved.
 * @pre it is non-NULL and it->base already holds the new base address.
 * @pre @p old_base is the base against which src, src_e, dst, dst_base, and
 *   end were computed, so each cached pointer yields a valid offset.
 * @param it Iterator whose cached pointers are to be rebased.
 * @param old_base The former base address the cached pointers were computed
 *   against.
 * @return None.
 * @post src, src_e, dst, dst_base, and end denote the same logical positions
 *   in the new buffer; all other
 *   fields and *sz are unchanged.
 * @par Side Effects:
 *   Writes only src, src_e, dst, dst_base, and end of *it; all other
 *   fields and the caller's length/capacity are left alone. No caller buffer
 *   bytes are moved. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   No memory functions are called, so there is no memory-function-based
 *   async-signal-safety concern; it is not formally async-signal-safe.
 */
/**
 * @brief Re-anchor cached iterator pointers after the buffer base moved.
 *
 * @details Reads the new base from it->base, which the caller must already
 *   have assigned, and rewrites src, src_e, dst, dst_base, and end by adding
 *   each cached pointer's JSTR_DIFF against @p old_base to that new base.
 *   *sz and every other iterator field are left untouched; no
 *   characters are inspected or moved.
 * @pre it is non-NULL and it->base already holds the new base address.
 * @pre @p old_base is the base against which src, src_e, dst, dst_base, and
 *   end were computed, so each cached pointer yields a valid offset.
 * @param it Iterator whose cached pointers are to be rebased.
 * @param old_base The former base address the cached pointers were computed
 *   against.
 * @return None.
 * @post src, src_e, dst, dst_base, and end denote the same logical positions
 *   in the new buffer; all other
 *   fields and *sz are unchanged.
 * @par Side Effects:
 *   Writes only src, src_e, dst, dst_base, and end of *it; all other
 *   fields and the caller's length/capacity are left alone. No caller buffer
 *   bytes are moved. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   No memory functions are called, so there is no memory-function-based
 *   async-signal-safety concern; it is not formally async-signal-safe.
 * @anchor spec_jstr_internal_inplace_rebase
 * @note The caller must assign it->base first; only the cached pointers are adjusted.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_rebase(jstr_internal_inplace_it_ty *it, uintptr_t old_base)
{
	JSTR_ASSERT_DEBUG(it->base != NULL, "inplace rebase: new base is NULL.");
	JSTR_ASSERT_DEBUG((uintptr_t)it->src >= old_base && (uintptr_t)it->src_e >= old_base && (uintptr_t)it->dst >= old_base && (uintptr_t)it->dst_base >= old_base && (uintptr_t)it->end >= old_base, "inplace rebase: cached pointer below old base.");
	char *const new_base = it->base;
	it->src = new_base + JSTR_DIFF(it->src, old_base);
	it->src_e = new_base + JSTR_DIFF(it->src_e, old_base);
	it->dst = new_base + JSTR_DIFF(it->dst, old_base);
	it->dst_base = new_base + JSTR_DIFF(it->dst_base, old_base);
	it->end = new_base + JSTR_DIFF(it->end, old_base);
}

/* Reserve room for the rebuild, then rebase every cached pointer onto the
 * possibly moved buffer. Returns 0 on success, -1 on allocation failure. */
static JSTR_ATTR_INLINE int
jstr_internal_inplace_grow_begin(jstr_internal_inplace_it_ty *it, char *JSTR_RESTRICT *s, size_t *sz, size_t *cap, size_t need)
{
	const uintptr_t old_base = (uintptr_t)*s;
	if (jstr_chk(jstr_reserve(s, sz, cap, need)))
		return -1;
	it->base = *s;
	jstr_internal_inplace_rebase(it, old_base);
	return 0;
}

/**
 * @brief Record the location and length of the next match to commit.
 *
 * @details Stores @p find_len in it->find_len and sets
 *   it->prefix_len = JSTR_DIFF(match, it->src), the byte distance from the
 *   current source cursor to the match. No buffer bytes are read or moved;
 *   this only prepares the iterator for a subsequent commit call.
 * @pre it is non-NULL and was initialized or rebased with a valid src/end
 *   range.
 * @pre @p match lies in [it->src, it->end], so the computed difference is
 *   non-negative and within the remaining scan range.
 * @param it Iterator to stage the match into.
 * @param match Pointer to the start of the match in the input buffer.
 * @param find_len Length in bytes of the matched substring.
 * @return None.
 * @post it->find_len == find_len, it->prefix_len is the distance from
 *   it->src to match; src, dst, and
 *   all other fields are unchanged.
 * @par Side Effects:
 *   Writes only it->find_len and it->prefix_len. No caller buffer bytes are
 *   read, compared, or moved; match is used only as an address for the
 *   difference. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   No memory functions are called, so there is no memory-function-based
 *   async-signal-safety concern; it is not formally async-signal-safe.
 */
/**
 * @brief Record the location and length of the next match to commit.
 *
 * @details Stores @p find_len in it->find_len and sets
 *   it->prefix_len = JSTR_DIFF(match, it->src), the byte distance from the
 *   current source cursor to the match. No buffer bytes are read or moved;
 *   this only prepares the iterator for a subsequent commit call.
 * @pre it is non-NULL and was initialized or rebased with a valid src/end
 *   range.
 * @pre @p match lies in [it->src, it->end], so the computed difference is
 *   non-negative and within the remaining scan range.
 * @param it Iterator to stage the match into.
 * @param match Pointer to the start of the match in the input buffer.
 * @param find_len Length in bytes of the matched substring.
 * @return None.
 * @post it->find_len == find_len, it->prefix_len is the distance from
 *   it->src to match; src, dst, and
 *   all other fields are unchanged.
 * @par Side Effects:
 *   Writes only it->find_len and it->prefix_len. No caller buffer bytes are
 *   read, compared, or moved; match is used only as an address for the
 *   difference. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   No memory functions are called, so there is no memory-function-based
 *   async-signal-safety concern; it is not formally async-signal-safe.
 * @anchor spec_jstr_internal_inplace_stage
 * @note Staging records a match address and length only; a later commit emits
 *   the replacement.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_stage(jstr_internal_inplace_it_ty *it, const char *match, size_t find_len)
{
	JSTR_ASSERT_DEBUG(match >= it->src, "inplace stage: match is before src.");
	JSTR_ASSERT_DEBUG(it->src > it->end || match <= it->end, "inplace stage: match is past end.");
	JSTR_ASSERT_DEBUG(match > it->end || find_len <= JSTR_DIFF(it->end, match), "inplace stage: match length is past end.");
	it->find_len = find_len;
	it->prefix_len = JSTR_DIFF(match, it->src);
}

/* n is a budget: 0 stops, (size_t)-1 is unlimited, anything else counts down. */
static JSTR_ATTR_INLINE int
jstr_internal_inplace_has_budget(const jstr_internal_inplace_it_ty *it)
{
	return it->n != 0;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_take_budget(jstr_internal_inplace_it_ty *it)
{
	if (it->n != 0 && it->n != (size_t)-1)
		--it->n;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_consumed(jstr_internal_inplace_it_ty *it, size_t changed_delta)
{
	it->changed += changed_delta;
	jstr_internal_inplace_take_budget(it);
	it->prev_zero = (it->find_len == 0);
}

/* An empty haystack admits at most one match at the end. */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_allow_one_empty(jstr_internal_inplace_it_ty *it)
{
	it->n = 1;
}

static JSTR_ATTR_INLINE int
jstr_internal_inplace_scan_memchr(jstr_internal_inplace_it_ty *it, int c, size_t *find_len)
{
	JSTR_ASSERT_DEBUG(it->src_e <= it->end, "inplace scan_memchr: source cursor is past end.");
	const char *const match = (const char *)memchr(it->src_e, c, (size_t)JSTR_DIFF(it->end, it->src_e));
	if (match == NULL)
		return 0;
	it->src_e = match;
	*find_len = 1;
	return 1;
}

static JSTR_ATTR_INLINE int
jstr_internal_inplace_scan_strchrnul(jstr_internal_inplace_it_ty *it, int c, size_t *find_len)
{
	JSTR_ASSERT_DEBUG(it->src_e <= it->end, "inplace scan_strchrnul: source cursor is past end.");
	const char *const match = jstr_strchrnul(it->src_e, c);
	if (*match == '\0')
		return 0;
	it->src_e = match;
	*find_len = 1;
	return 1;
}

static JSTR_ATTR_INLINE int
jstr_internal_inplace_scan_memmem(jstr_internal_inplace_it_ty *it, const jstr_twoway_ty *t, const char *find, size_t find_len, size_t *match_len)
{
	JSTR_ASSERT_DEBUG(it->src_e <= it->end, "inplace scan_memmem: source cursor is past end.");
	const char *const match = (const char *)jstr_memmem_exec(t, it->src_e, (size_t)JSTR_DIFF(it->end, it->src_e), find, find_len);
	if (match == NULL)
		return 0;
	it->src_e = match;
	*match_len = find_len;
	return 1;
}

static JSTR_ATTR_INLINE int
jstr_internal_inplace_scan_reject(jstr_internal_inplace_it_ty *it, const char *reject, size_t *find_len)
{
	JSTR_ASSERT_DEBUG(it->src_e <= it->end, "inplace scan_reject: source cursor is past end.");
	it->src_e += strcspn(it->src_e, reject);
	if (*it->src_e == '\0')
		return 0;
	*find_len = strspn(it->src_e, reject);
	return 1;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_assert_commit(const jstr_internal_inplace_it_ty *it)
{
	(void)it;
	JSTR_ASSERT_DEBUG(it->src > it->end || it->prefix_len <= JSTR_DIFF(it->end, it->src), "inplace commit: prefix is past end.");
	JSTR_ASSERT_DEBUG(it->src > it->end || it->find_len <= JSTR_DIFF(it->end, it->src) - it->prefix_len, "inplace commit: match is past end.");
}

/**
 * @brief Commit a staged match by emitting its prefix and replacement.
 *
 * @details Moves it->prefix_len bytes from it->src to it->dst when they
 *   differ, advances dst by that prefix, copies @p rplc_len bytes from @p rplc
 *   with jstr_mempcpy and advances dst again, then advances src by
 *   prefix_len + find_len. If it->zero is JSTR_INPLACE_ZERO_ADVANCE and the
 *   match was empty (find_len == 0) with src still before end, one extra byte
 *   is copied from src to dst and both cursors advance. Finally src_e is
 *   refreshed to src.
 * @pre it is initialized and staged so prefix_len/find_len describe a valid
 *   match whose source range is still within [src, end].
 * @pre @p rplc is non-NULL iff @p rplc_len > 0 and then points to rplc_len
 *   readable bytes. The destination at it->dst has room for prefix_len +
 *   rplc_len bytes plus one for the zero-advance case; capacity is the
 *   caller's responsibility and is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param rplc Replacement bytes to emit, or NULL when rplc_len is zero.
 * @param rplc_len Number of replacement bytes to copy.
 * @return None.
 * @post dst and src have advanced past the emitted bytes and consumed input,
 *   src_e equals src; changed,
 *   sz, n, base, and dst_base are unchanged.
 * @par Side Effects:
 *   Writes it->dst, it->src, and it->src_e, plus the byte
 *   at *it->dst in the zero-advance case. Moves prefix_len bytes from src to
 *   dst (when different) and rplc_len bytes from rplc into the caller's
 *   destination buffer. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls memmove and jstr_mempcpy, which are not async-signal-safe in the
 *   strict POSIX sense, so this helper is not either.
 */
/**
 * @brief Commit a staged match by emitting its prefix and replacement.
 *
 * @details Moves it->prefix_len bytes from it->src to it->dst when they
 *   differ, advances dst by that prefix, copies @p rplc_len bytes from @p rplc
 *   with jstr_mempcpy and advances dst again, then advances src by
 *   prefix_len + find_len. If it->zero is JSTR_INPLACE_ZERO_ADVANCE and the
 *   match was empty (find_len == 0) with src still before end, one extra byte
 *   is copied from src to dst and both cursors advance. Finally src_e is
 *   refreshed to src.
 * @pre it is initialized and staged so prefix_len/find_len describe a valid
 *   match whose source range is still within [src, end].
 * @pre @p rplc is non-NULL iff @p rplc_len > 0 and then points to rplc_len
 *   readable bytes. The destination at it->dst has room for prefix_len +
 *   rplc_len bytes plus one for the zero-advance case; capacity is the
 *   caller's responsibility and is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param rplc Replacement bytes to emit, or NULL when rplc_len is zero.
 * @param rplc_len Number of replacement bytes to copy.
 * @return None.
 * @post dst and src have advanced past the emitted bytes and consumed input,
 *   src_e equals src; changed,
 *   sz, n, base, and dst_base are unchanged.
 * @par Side Effects:
 *   Writes it->dst, it->src, and it->src_e, plus the byte
 *   at *it->dst in the zero-advance case. Moves prefix_len bytes from src to
 *   dst (when different) and rplc_len bytes from rplc into the caller's
 *   destination buffer. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls memmove and jstr_mempcpy, which are not async-signal-safe in the
 *   strict POSIX sense, so this helper is not either.
 * @anchor spec_jstr_internal_inplace_commit
 * @note The destination must already have capacity; capacity is the
 *   caller's responsibility.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_commit_prefix(jstr_internal_inplace_it_ty *it)
{
	jstr_internal_inplace_assert_commit(it);
	if (it->dst != it->src)
		memmove(it->dst, it->src, it->prefix_len);
	it->dst += it->prefix_len;
	it->src += it->prefix_len;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_commit_advance(jstr_internal_inplace_it_ty *it)
{
	it->src += it->find_len;
	it->prev_end = JSTR_DIFF(it->src, it->base);
	if (it->zero == JSTR_INPLACE_ZERO_ADVANCE && it->find_len == 0 && it->src < it->end) {
		*it->dst = *it->src;
		++it->dst;
		++it->src;
	}
	it->src_e = it->src;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_commit(jstr_internal_inplace_it_ty *it, const char *rplc, size_t rplc_len)
{
	JSTR_ASSERT_DEBUG(rplc != NULL || rplc_len == 0, "inplace commit: NULL replacement with nonzero length.");
	jstr_internal_inplace_commit_prefix(it);
	if (rplc_len)
		it->dst = (char *)jstr_mempcpy(it->dst, rplc, rplc_len);
	jstr_internal_inplace_commit_advance(it);
}

static JSTR_ATTR_INLINE int
jstr_internal_inplace_commit_consumed(jstr_internal_inplace_it_ty *it, const char *rplc, size_t rplc_len, size_t changed_delta)
{
	jstr_internal_inplace_commit(it, rplc, rplc_len);
	jstr_internal_inplace_consumed(it, changed_delta);
	return it->n != 0;
}

/**
 * @brief Commit a staged match whose replacement the caller writes itself.
 *
 * @details Moves it->prefix_len bytes from src to dst when they differ, then
 *   advances dst by prefix_len + @p emit_len without copying replacement
 *   bytes, since the caller has already written them into the reserved gap.
 *   It then advances src by prefix_len + find_len, applies the same
 *   JSTR_INPLACE_ZERO_ADVANCE one-byte copy when find_len == 0 and src < end,
 *   and finally refreshes src_e.
 * @pre it is initialized and staged with a valid prefix_len/find_len.
 * @pre @p emit_len must equal the number of replacement bytes the caller
 *   actually wrote at it->dst + it->prefix_len, and the destination must have
 *   room for prefix_len + emit_len bytes plus one for zero-advance; capacity
 *   is the caller's responsibility and is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param emit_len Number of caller-written replacement bytes to skip in dst;
 *   must equal the bytes actually written.
 * @return None.
 * @post dst advanced by prefix_len + emit_len and src by prefix_len +
 *   find_len and src_e equals src; no replacement bytes are copied by this
 *   helper.
 * @par Side Effects:
 *   Writes it->dst, it->src, and it->src_e, plus the byte
 *   at *it->dst in the zero-advance case. Moves only prefix_len bytes from
 *   src to dst (when different); the caller owns the replacement bytes. No
 *   allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls memmove, which is not async-signal-safe in the strict POSIX sense,
 *   so this helper is not either.
 */
/**
 * @brief Commit a staged match whose replacement the caller writes itself.
 *
 * @details Moves it->prefix_len bytes from src to dst when they differ, then
 *   advances dst by prefix_len + @p emit_len without copying replacement
 *   bytes, since the caller has already written them into the reserved gap.
 *   It then advances src by prefix_len + find_len, applies the same
 *   JSTR_INPLACE_ZERO_ADVANCE one-byte copy when find_len == 0 and src < end,
 *   and finally refreshes src_e.
 * @pre it is initialized and staged with a valid prefix_len/find_len.
 * @pre @p emit_len must equal the number of replacement bytes the caller
 *   actually wrote at it->dst + it->prefix_len, and the destination must have
 *   room for prefix_len + emit_len bytes plus one for zero-advance; capacity
 *   is the caller's responsibility and is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param emit_len Number of caller-written replacement bytes to skip in dst;
 *   must equal the bytes actually written.
 * @return None.
 * @post dst advanced by prefix_len + emit_len and src by prefix_len +
 *   find_len and src_e equals src; no replacement bytes are copied by this
 *   helper.
 * @par Side Effects:
 *   Writes it->dst, it->src, and it->src_e, plus the byte
 *   at *it->dst in the zero-advance case. Moves only prefix_len bytes from
 *   src to dst (when different); the caller owns the replacement bytes. No
 *   allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls memmove, which is not async-signal-safe in the strict POSIX sense,
 *   so this helper is not either.
 * @anchor spec_jstr_internal_inplace_commit_manual
 * @note The helper skips emit_len bytes without copying replacement data, so
 *   the caller must write those bytes first.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_commit_manual(jstr_internal_inplace_it_ty *it, size_t emit_len)
{
	jstr_internal_inplace_commit_prefix(it);
	it->dst += emit_len;
	jstr_internal_inplace_commit_advance(it);
}

static JSTR_ATTR_INLINE int
jstr_internal_inplace_commit_manual_consumed(jstr_internal_inplace_it_ty *it, size_t emit_len, size_t changed_delta)
{
	jstr_internal_inplace_commit_manual(it, emit_len);
	jstr_internal_inplace_consumed(it, changed_delta);
	return it->n != 0;
}

/**
 * @brief Commit a staged match with an overlap-safe replacement move.
 *
 * @details Like jstr_internal_inplace_commit, it moves it->prefix_len bytes
 *   from src to dst when they differ, then emits the replacement with
 *   jstr_mempmove(it->dst + it->prefix_len, rplc, rplc_len), which is safe
 *   when the source and destination ranges overlap. It then advances src by
 *   prefix_len + find_len, refreshes src_e.
 *   Unlike the plain commit it performs no zero-advance byte copy; a zero
 *   @p rplc_len simply emits nothing.
 * @pre it is initialized and staged with a valid prefix_len/find_len.
 * @pre @p rplc is non-NULL iff @p rplc_len > 0 and then points to rplc_len
 *   readable bytes; overlapping the destination is explicitly allowed. The
 *   destination has room for prefix_len + rplc_len bytes; capacity is the
 *   caller's responsibility and is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param rplc Replacement bytes, possibly overlapping dst, or NULL if empty.
 * @param rplc_len Number of replacement bytes to move.
 * @return None.
 * @post dst and src have advanced past the emitted bytes and consumed input,
 *   src_e equals src; zero,
 *   changed, sz, n, base, and dst_base are unchanged.
 * @par Side Effects:
 *   Writes it->dst, it->src, and it->src_e. Moves
 *   prefix_len bytes from src to dst (when different) and rplc_len bytes
 *   from rplc into the destination buffer, tolerating overlap. No
 *   allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls memmove and jstr_mempmove, which are not async-signal-safe in the
 *   strict POSIX sense, so this helper is not either.
 */
/**
 * @brief Commit a staged match with an overlap-safe replacement move.
 *
 * @details Like jstr_internal_inplace_commit, it moves it->prefix_len bytes
 *   from src to dst when they differ, then emits the replacement with
 *   jstr_mempmove(it->dst + it->prefix_len, rplc, rplc_len), which is safe
 *   when the source and destination ranges overlap. It then advances src by
 *   prefix_len + find_len, refreshes src_e.
 *   Unlike the plain commit it performs no zero-advance byte copy; a zero
 *   @p rplc_len simply emits nothing.
 * @pre it is initialized and staged with a valid prefix_len/find_len.
 * @pre @p rplc is non-NULL iff @p rplc_len > 0 and then points to rplc_len
 *   readable bytes; overlapping the destination is explicitly allowed. The
 *   destination has room for prefix_len + rplc_len bytes; capacity is the
 *   caller's responsibility and is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param rplc Replacement bytes, possibly overlapping dst, or NULL if empty.
 * @param rplc_len Number of replacement bytes to move.
 * @return None.
 * @post dst and src have advanced past the emitted bytes and consumed input,
 *   src_e equals src; zero,
 *   changed, sz, n, base, and dst_base are unchanged.
 * @par Side Effects:
 *   Writes it->dst, it->src, and it->src_e. Moves
 *   prefix_len bytes from src to dst (when different) and rplc_len bytes
 *   from rplc into the destination buffer, tolerating overlap. No
 *   allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls memmove and jstr_mempmove, which are not async-signal-safe in the
 *   strict POSIX sense, so this helper is not either.
 * @anchor spec_jstr_internal_inplace_commit_ov
 * @note Unlike the plain commit, this path uses overlap-safe moves and
 *   performs no zero-advance byte copy.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_commit_ov(jstr_internal_inplace_it_ty *it, const char *rplc, size_t rplc_len)
{
	JSTR_ASSERT_DEBUG(rplc != NULL || rplc_len == 0, "inplace commit_ov: NULL replacement with nonzero length.");
	jstr_internal_inplace_commit_prefix(it);
	it->dst = (char *)jstr_mempmove(it->dst, rplc, rplc_len);
	it->src += it->find_len;
	it->prev_end = JSTR_DIFF(it->src, it->base);
	it->src_e = it->src;
}

/**
 * @brief Finish the in-place result and publish the new caller length.
 *
 * @details Calls jstr_stpmove_len(it->dst, it->src, JSTR_DIFF(it->end,
 *   it->src)) to relocate the remaining tail and terminate the result, then
 *   writes the base-relative end offset into *it->sz and returns it->changed.
 *   This completes the NUL-terminated string and updates the caller's length.
 * @pre it was initialized and driven through the commit helpers, so dst, src,
 *   and end delimit the final tail and it->sz points to writable storage.
 * @pre All pointers in it are valid and it->sz is non-NULL.
 * @param it Iterator to finalize; its sz member targets the caller's length.
 * @return it->changed, the accumulated change count from the in-place loop.
 * @post *it->sz holds the final length measured from it->base, the buffer at
 *   it->base holds the NUL-terminated result; all other iterator fields are
 *   unchanged.
 * @par Side Effects:
 *   Writes the caller's length *it->sz, copies/terminates tail bytes at
 *   it->dst via jstr_stpmove_len. All other iterator
 *   fields are left unchanged. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls jstr_stpmove_len, a memory/string move routine that is not
 *   async-signal-safe in the strict POSIX sense, so this helper is not either.
 */
/**
 * @brief Finish the in-place result and publish the new caller length.
 *
 * @details Calls jstr_stpmove_len(it->dst, it->src, JSTR_DIFF(it->end,
 *   it->src)) to relocate the remaining tail and terminate the result, then
 *   writes the base-relative end offset into *it->sz and returns it->changed.
 *   This completes the NUL-terminated string and updates the caller's length.
 * @pre it was initialized and driven through the commit helpers, so dst, src,
 *   and end delimit the final tail and it->sz points to writable storage.
 * @pre All pointers in it are valid and it->sz is non-NULL.
 * @param it Iterator to finalize; its sz member targets the caller's length.
 * @return it->changed, the accumulated change count from the in-place loop.
 * @post *it->sz holds the final length measured from it->base, the buffer at
 *   it->base holds the NUL-terminated result; all other iterator fields are
 *   unchanged.
 * @par Side Effects:
 *   Writes the caller's length *it->sz, copies/terminates tail bytes at
 *   it->dst via jstr_stpmove_len. All other iterator
 *   fields are left unchanged. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls jstr_stpmove_len, a memory/string move routine that is not
 *   async-signal-safe in the strict POSIX sense, so this helper is not either.
 * @anchor spec_jstr_internal_inplace_finalize
 * @note Publishes the final length through *it->sz and returns the
 *   accumulated change count.
 */
static JSTR_ATTR_INLINE size_t
jstr_internal_inplace_finalize(jstr_internal_inplace_it_ty *it)
{
	JSTR_ASSERT_DEBUG(it->src <= it->end, "inplace finalize: src is past end.");
	JSTR_ASSERT_DEBUG(it->dst <= it->src, "inplace finalize: dst is past src.");
	const size_t changed = it->changed;
	*it->sz = JSTR_DIFF(jstr_stpmove_len(it->dst, it->src, JSTR_DIFF(it->end, it->src)), it->base);
	return changed;
}

/* Move the remaining tail to dst, terminate it, and return the result length
 * relative to out_base. */
static JSTR_ATTR_INLINE size_t
jstr_internal_inplace_finish_rebuild(jstr_internal_inplace_it_ty *it, char *out_base)
{
	return JSTR_DIFF(jstr_stpmove_len(it->dst, it->src, JSTR_DIFF(it->end, it->src)), out_base);
}

#endif /* JSTR_INTERNAL_INPLACE_H */
