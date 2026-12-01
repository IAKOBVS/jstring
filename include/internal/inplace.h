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

typedef enum jstr_internal_inplace_phase_ty {
	JSTR_INPLACE_PHASE_INIT = 0,
	JSTR_INPLACE_PHASE_SCAN,
	JSTR_INPLACE_PHASE_STAGED,
	JSTR_INPLACE_PHASE_GROW,
	JSTR_INPLACE_PHASE_REBASE,
	JSTR_INPLACE_PHASE_REBUILD,
	JSTR_INPLACE_PHASE_DONE,
	JSTR_INPLACE_PHASE_ERR
} jstr_internal_inplace_phase_ty;

typedef struct jstr_internal_inplace_it_ty {
	char *base;
	char *dst_base;
	char *dst;
	const char *src;
	const char *src_e;
	const char *end;
	size_t *sz;
	size_t *cap;
	size_t n;
	size_t changed;
	size_t find_len;
	size_t prefix_len;
	int prev_zero;
	int matched_at_end;
	jstr_internal_inplace_zero_ty zero;
	jstr_internal_inplace_phase_ty phase;
} jstr_internal_inplace_it_ty;

/**
 * @brief Initialize an in-place iterator over a caller-owned buffer.
 *
 * @details Populates every field of @p it from @p base, @p sz, @p cap,
 *   @p start_idx, @p n, and @p zero. The source and destination cursors all
 *   start at base + start_idx, the scan end is base + *sz, the counters
 *   changed/find_len/prefix_len start at zero, prev_zero is set to 1, and
 *   matched_at_end is set to 0. No characters are inspected or moved.
 * @pre it is non-NULL and points to writable iterator storage.
 * @pre base points to a valid buffer of at least *sz bytes, and sz and cap are
 *   non-NULL; start_idx <= *sz so base + start_idx is in range.
 * @param it Iterator object to initialize.
 * @param base Base address of the caller-owned character buffer.
 * @param sz Pointer to the caller's current length, read to compute end.
 * @param cap Pointer to the caller's capacity; stored but not read here.
 * @param start_idx Index at which scanning and writing begin.
 * @param n Operation-specific count stored verbatim in it->n.
 * @param zero Zero-length-match handling mode stored in it->zero.
 * @return None.
 * @post All 16 fields of *it hold their derived starting values and no caller
 *   buffer bytes have been modified.
 * @par Side Effects:
 *   Writes every field of *it: base, dst_base, dst, src, src_e, end, sz, cap,
 *   n, changed, find_len, prefix_len, prev_zero, matched_at_end, zero, and
 *   phase.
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
 * @details Populates every field of @p it from @p base, @p sz, @p cap,
 *   @p start_idx, @p n, and @p zero. The source and destination cursors all
 *   start at base + start_idx, the scan end is base + *sz, the counters
 *   changed/find_len/prefix_len start at zero, prev_zero is set to 1, and
 *   matched_at_end is set to 0. No characters are inspected or moved.
 * @pre it is non-NULL and points to writable iterator storage.
 * @pre base points to a valid buffer of at least *sz bytes, and sz and cap are
 *   non-NULL; start_idx <= *sz so base + start_idx is in range.
 * @param it Iterator object to initialize.
 * @param base Base address of the caller-owned character buffer.
 * @param sz Pointer to the caller's current length, read to compute end.
 * @param cap Pointer to the caller's capacity; stored but not read here.
 * @param start_idx Index at which scanning and writing begin.
 * @param n Operation-specific count stored verbatim in it->n.
 * @param zero Zero-length-match handling mode stored in it->zero.
 * @return None.
 * @post All 16 fields of *it hold their derived starting values and no caller
 *   buffer bytes have been modified.
 * @par Side Effects:
 *   Writes every field of *it: base, dst_base, dst, src, src_e, end, sz, cap,
 *   n, changed, find_len, prefix_len, prev_zero, matched_at_end, zero, and
 *   phase.
 *   Reads *sz to compute end; no caller buffer bytes are moved. No allocation,
 *   I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   No memory functions are called, so there is no memory-function-based
 *   async-signal-safety concern; it is not formally async-signal-safe.
 * @anchor spec_jstr_internal_inplace_init
 * @note The phase starts at SCAN and the cursors are derived from start_idx
 *   and *sz; no source bytes are inspected.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_init(jstr_internal_inplace_it_ty *it, char *base, size_t *sz, size_t *cap, size_t start_idx, size_t n, jstr_internal_inplace_zero_ty zero)
{
	it->base = base;
	it->dst_base = base;
	it->dst = base + start_idx;
	it->src = base + start_idx;
	it->src_e = base + start_idx;
	it->end = base + *sz;
	it->sz = sz;
	it->cap = cap;
	it->n = n;
	it->changed = 0;
	it->find_len = 0;
	it->prefix_len = 0;
	it->prev_zero = 1;
	it->matched_at_end = 0;
	it->zero = zero;
	it->phase = JSTR_INPLACE_PHASE_SCAN;
}

/**
 * @brief Re-anchor cached iterator pointers after the buffer base moved.
 *
 * @details Reads the new base from it->base, which the caller must already
 *   have assigned, and rewrites src, src_e, dst, dst_base, and end by adding
 *   each cached pointer's JSTR_DIFF against @p old_base to that new base.
 *   *sz, *cap, and every other iterator field are left untouched; no
 *   characters are inspected or moved.
 * @pre it is non-NULL and it->base already holds the new base address.
 * @pre @p old_base is the base against which src, src_e, dst, dst_base, and
 *   end were computed, so each cached pointer yields a valid offset.
 * @param it Iterator whose cached pointers are to be rebased.
 * @param old_base The former base address the cached pointers were computed
 *   against.
 * @return None.
 * @post src, src_e, dst, dst_base, and end denote the same logical positions
 *   in the new buffer, and phase is JSTR_INPLACE_PHASE_REBASE; all other
 *   fields, *sz, and *cap are unchanged.
 * @par Side Effects:
 *   Writes only src, src_e, dst, dst_base, end, and phase of *it; all other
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
 *   *sz, *cap, and every other iterator field are left untouched; no
 *   characters are inspected or moved.
 * @pre it is non-NULL and it->base already holds the new base address.
 * @pre @p old_base is the base against which src, src_e, dst, dst_base, and
 *   end were computed, so each cached pointer yields a valid offset.
 * @param it Iterator whose cached pointers are to be rebased.
 * @param old_base The former base address the cached pointers were computed
 *   against.
 * @return None.
 * @post src, src_e, dst, dst_base, and end denote the same logical positions
 *   in the new buffer, and phase is JSTR_INPLACE_PHASE_REBASE; all other
 *   fields, *sz, and *cap are unchanged.
 * @par Side Effects:
 *   Writes only src, src_e, dst, dst_base, end, and phase of *it; all other
 *   fields and the caller's length/capacity are left alone. No caller buffer
 *   bytes are moved. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   No memory functions are called, so there is no memory-function-based
 *   async-signal-safety concern; it is not formally async-signal-safe.
 * @anchor spec_jstr_internal_inplace_rebase
 * @note The caller must assign it->base first; only the cached pointers and
 *   phase are adjusted.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_rebase(jstr_internal_inplace_it_ty *it, uintptr_t old_base)
{
	char *const new_base = it->base;
	it->src = new_base + JSTR_DIFF(it->src, old_base);
	it->src_e = new_base + JSTR_DIFF(it->src_e, old_base);
	it->dst = new_base + JSTR_DIFF(it->dst, old_base);
	it->dst_base = new_base + JSTR_DIFF(it->dst_base, old_base);
	it->end = new_base + JSTR_DIFF(it->end, old_base);
	it->phase = JSTR_INPLACE_PHASE_REBASE;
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
 *   it->src to match, and phase is JSTR_INPLACE_PHASE_STAGED; src, dst, and
 *   all other fields are unchanged.
 * @par Side Effects:
 *   Writes only it->find_len, it->prefix_len, and it->phase. No caller buffer bytes are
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
 *   it->src to match, and phase is JSTR_INPLACE_PHASE_STAGED; src, dst, and
 *   all other fields are unchanged.
 * @par Side Effects:
 *   Writes only it->find_len, it->prefix_len, and it->phase. No caller buffer bytes are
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
	it->find_len = find_len;
	it->prefix_len = JSTR_DIFF(match, it->src);
	it->phase = JSTR_INPLACE_PHASE_STAGED;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_mark_grow(jstr_internal_inplace_it_ty *it)
{
	it->phase = JSTR_INPLACE_PHASE_GROW;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_mark_rebuild(jstr_internal_inplace_it_ty *it)
{
	it->phase = JSTR_INPLACE_PHASE_REBUILD;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_mark_done(jstr_internal_inplace_it_ty *it)
{
	it->phase = JSTR_INPLACE_PHASE_DONE;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_mark_error(jstr_internal_inplace_it_ty *it)
{
	it->phase = JSTR_INPLACE_PHASE_ERR;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_consumed(jstr_internal_inplace_it_ty *it, size_t changed_delta)
{
	it->changed += changed_delta;
	if (it->n && it->n != (size_t)-1)
		--it->n;
	it->prev_zero = (it->find_len == 0);
	if (it->phase != JSTR_INPLACE_PHASE_REBUILD)
		it->phase = JSTR_INPLACE_PHASE_SCAN;
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_leave_staged(jstr_internal_inplace_it_ty *it, jstr_internal_inplace_phase_ty phase)
{
	if (it->phase == JSTR_INPLACE_PHASE_STAGED)
		it->phase = phase;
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
 *   refreshed to src and matched_at_end is set to (src_e == end).
 * @pre it is initialized and staged so prefix_len/find_len describe a valid
 *   match whose source range is still within [src, end].
 * @pre @p rplc is non-NULL iff @p rplc_len > 0 and then points to rplc_len
 *   readable bytes. The destination at it->dst has room for prefix_len +
 *   rplc_len bytes plus one for the zero-advance case; capacity is the
 *   caller's responsibility and it->cap is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param rplc Replacement bytes to emit, or NULL when rplc_len is zero.
 * @param rplc_len Number of replacement bytes to copy.
 * @return None.
 * @post dst and src have advanced past the emitted bytes and consumed input,
 *   src_e equals src, matched_at_end reflects whether src reached end, and
 *   phase advances to JSTR_INPLACE_PHASE_SCAN when it was STAGED; changed,
 *   sz, cap, n, base, and dst_base are unchanged.
 * @par Side Effects:
 *   Writes it->dst, it->src, it->src_e, it->matched_at_end, and possibly
 *   it->phase, plus the byte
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
 *   refreshed to src and matched_at_end is set to (src_e == end).
 * @pre it is initialized and staged so prefix_len/find_len describe a valid
 *   match whose source range is still within [src, end].
 * @pre @p rplc is non-NULL iff @p rplc_len > 0 and then points to rplc_len
 *   readable bytes. The destination at it->dst has room for prefix_len +
 *   rplc_len bytes plus one for the zero-advance case; capacity is the
 *   caller's responsibility and it->cap is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param rplc Replacement bytes to emit, or NULL when rplc_len is zero.
 * @param rplc_len Number of replacement bytes to copy.
 * @return None.
 * @post dst and src have advanced past the emitted bytes and consumed input,
 *   src_e equals src, matched_at_end reflects whether src reached end, and
 *   phase advances to JSTR_INPLACE_PHASE_SCAN when it was STAGED; changed,
 *   sz, cap, n, base, and dst_base are unchanged.
 * @par Side Effects:
 *   Writes it->dst, it->src, it->src_e, it->matched_at_end, and possibly
 *   it->phase, plus the byte
 *   at *it->dst in the zero-advance case. Moves prefix_len bytes from src to
 *   dst (when different) and rplc_len bytes from rplc into the caller's
 *   destination buffer. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls memmove and jstr_mempcpy, which are not async-signal-safe in the
 *   strict POSIX sense, so this helper is not either.
 * @anchor spec_jstr_internal_inplace_commit
 * @note The destination must already have capacity; it->cap is not consulted
 *   by this helper.
 */
static JSTR_ATTR_INLINE void
jstr_internal_inplace_commit(jstr_internal_inplace_it_ty *it, const char *rplc, size_t rplc_len)
{
	if (it->dst != it->src)
		memmove(it->dst, it->src, it->prefix_len);
	it->dst += it->prefix_len;
	if (rplc_len)
		it->dst = (char *)jstr_mempcpy(it->dst, rplc, rplc_len);
	it->src += it->prefix_len + it->find_len;
	if (it->zero == JSTR_INPLACE_ZERO_ADVANCE && it->find_len == 0 && it->src < it->end) {
		*it->dst = *it->src;
		++it->dst;
		++it->src;
	}
	it->src_e = it->src;
	it->matched_at_end = (it->src_e == it->end);
	jstr_internal_inplace_leave_staged(it, JSTR_INPLACE_PHASE_SCAN);
}

/**
 * @brief Commit a staged match whose replacement the caller writes itself.
 *
 * @details Moves it->prefix_len bytes from src to dst when they differ, then
 *   advances dst by prefix_len + @p emit_len without copying replacement
 *   bytes, since the caller has already written them into the reserved gap.
 *   It then advances src by prefix_len + find_len, applies the same
 *   JSTR_INPLACE_ZERO_ADVANCE one-byte copy when find_len == 0 and src < end,
 *   and finally refreshes src_e and matched_at_end.
 * @pre it is initialized and staged with a valid prefix_len/find_len.
 * @pre @p emit_len must equal the number of replacement bytes the caller
 *   actually wrote at it->dst + it->prefix_len, and the destination must have
 *   room for prefix_len + emit_len bytes plus one for zero-advance; capacity
 *   is the caller's responsibility and it->cap is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param emit_len Number of caller-written replacement bytes to skip in dst;
 *   must equal the bytes actually written.
 * @return None.
 * @post dst advanced by prefix_len + emit_len and src by prefix_len +
 *   find_len, src_e equals src, matched_at_end is updated, and phase advances
 *   to JSTR_INPLACE_PHASE_SCAN when it was STAGED; no replacement bytes are
 *   copied by this helper.
 * @par Side Effects:
 *   Writes it->dst, it->src, it->src_e, it->matched_at_end, and possibly
 *   it->phase, plus the byte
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
 *   and finally refreshes src_e and matched_at_end.
 * @pre it is initialized and staged with a valid prefix_len/find_len.
 * @pre @p emit_len must equal the number of replacement bytes the caller
 *   actually wrote at it->dst + it->prefix_len, and the destination must have
 *   room for prefix_len + emit_len bytes plus one for zero-advance; capacity
 *   is the caller's responsibility and it->cap is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param emit_len Number of caller-written replacement bytes to skip in dst;
 *   must equal the bytes actually written.
 * @return None.
 * @post dst advanced by prefix_len + emit_len and src by prefix_len +
 *   find_len, src_e equals src, matched_at_end is updated, and phase advances
 *   to JSTR_INPLACE_PHASE_SCAN when it was STAGED; no replacement bytes are
 *   copied by this helper.
 * @par Side Effects:
 *   Writes it->dst, it->src, it->src_e, it->matched_at_end, and possibly
 *   it->phase, plus the byte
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
	if (it->dst != it->src)
		memmove(it->dst, it->src, it->prefix_len);
	it->dst += it->prefix_len + emit_len;
	it->src += it->prefix_len + it->find_len;
	if (it->zero == JSTR_INPLACE_ZERO_ADVANCE && it->find_len == 0 && it->src < it->end) {
		*it->dst = *it->src;
		++it->dst;
		++it->src;
	}
	it->src_e = it->src;
	it->matched_at_end = (it->src_e == it->end);
	jstr_internal_inplace_leave_staged(it, JSTR_INPLACE_PHASE_SCAN);
}

static JSTR_ATTR_INLINE void
jstr_internal_inplace_commit_manual_rebuild(jstr_internal_inplace_it_ty *it, size_t emit_len)
{
	if (it->dst != it->src)
		memmove(it->dst, it->src, it->prefix_len);
	it->dst += it->prefix_len + emit_len;
	it->src += it->prefix_len + it->find_len;
	if (it->zero == JSTR_INPLACE_ZERO_ADVANCE && it->find_len == 0 && it->src < it->end) {
		*it->dst = *it->src;
		++it->dst;
		++it->src;
	}
	it->src_e = it->src;
	it->matched_at_end = (it->src_e == it->end);
	jstr_internal_inplace_leave_staged(it, JSTR_INPLACE_PHASE_REBUILD);
}

/**
 * @brief Commit a staged match with an overlap-safe replacement move.
 *
 * @details Like jstr_internal_inplace_commit, it moves it->prefix_len bytes
 *   from src to dst when they differ, then emits the replacement with
 *   jstr_mempmove(it->dst + it->prefix_len, rplc, rplc_len), which is safe
 *   when the source and destination ranges overlap. It then advances src by
 *   prefix_len + find_len, refreshes src_e, and recomputes matched_at_end.
 *   Unlike the plain commit it performs no zero-advance byte copy; a zero
 *   @p rplc_len simply emits nothing.
 * @pre it is initialized and staged with a valid prefix_len/find_len.
 * @pre @p rplc is non-NULL iff @p rplc_len > 0 and then points to rplc_len
 *   readable bytes; overlapping the destination is explicitly allowed. The
 *   destination has room for prefix_len + rplc_len bytes; capacity is the
 *   caller's responsibility and it->cap is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param rplc Replacement bytes, possibly overlapping dst, or NULL if empty.
 * @param rplc_len Number of replacement bytes to move.
 * @return None.
 * @post dst and src have advanced past the emitted bytes and consumed input,
 *   src_e equals src, matched_at_end reflects whether src reached end, and
 *   phase remains JSTR_INPLACE_PHASE_REBUILD when it was REBUILD; zero,
 *   changed, sz, cap, n, base, and dst_base are unchanged.
 * @par Side Effects:
 *   Writes it->dst, it->src, it->src_e, it->matched_at_end, and possibly
 *   it->phase. Moves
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
 *   prefix_len + find_len, refreshes src_e, and recomputes matched_at_end.
 *   Unlike the plain commit it performs no zero-advance byte copy; a zero
 *   @p rplc_len simply emits nothing.
 * @pre it is initialized and staged with a valid prefix_len/find_len.
 * @pre @p rplc is non-NULL iff @p rplc_len > 0 and then points to rplc_len
 *   readable bytes; overlapping the destination is explicitly allowed. The
 *   destination has room for prefix_len + rplc_len bytes; capacity is the
 *   caller's responsibility and it->cap is not checked here.
 * @param it Iterator holding the staged match and cursors.
 * @param rplc Replacement bytes, possibly overlapping dst, or NULL if empty.
 * @param rplc_len Number of replacement bytes to move.
 * @return None.
 * @post dst and src have advanced past the emitted bytes and consumed input,
 *   src_e equals src, matched_at_end reflects whether src reached end, and
 *   phase remains JSTR_INPLACE_PHASE_REBUILD when it was REBUILD; zero,
 *   changed, sz, cap, n, base, and dst_base are unchanged.
 * @par Side Effects:
 *   Writes it->dst, it->src, it->src_e, it->matched_at_end, and possibly
 *   it->phase. Moves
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
	if (it->dst != it->src)
		memmove(it->dst, it->src, it->prefix_len);
	it->dst = (char *)jstr_mempmove(it->dst + it->prefix_len, rplc, rplc_len);
	it->src += it->prefix_len + it->find_len;
	it->src_e = it->src;
	it->matched_at_end = (it->src_e == it->end);
	jstr_internal_inplace_leave_staged(it, JSTR_INPLACE_PHASE_REBUILD);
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
 *   it->base holds the NUL-terminated result, and phase is
 *   JSTR_INPLACE_PHASE_DONE; all other iterator fields are unchanged.
 * @par Side Effects:
 *   Writes the caller's length *it->sz, copies/terminates tail bytes at
 *   it->dst via jstr_stpmove_len, and writes it->phase. All other iterator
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
 *   it->base holds the NUL-terminated result, and phase is
 *   JSTR_INPLACE_PHASE_DONE; all other iterator fields are unchanged.
 * @par Side Effects:
 *   Writes the caller's length *it->sz, copies/terminates tail bytes at
 *   it->dst via jstr_stpmove_len, and writes it->phase. All other iterator
 *   fields are left unchanged. No allocation, I/O, or global state is touched.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; the iterator is caller-owned
 *   and must not be shared concurrently. No allocation or I/O is performed.
 *   Calls jstr_stpmove_len, a memory/string move routine that is not
 *   async-signal-safe in the strict POSIX sense, so this helper is not either.
 * @anchor spec_jstr_internal_inplace_finalize
 * @note Publishes the final length through *it->sz, sets phase to DONE and
 *   returns the accumulated change count.
 */
static JSTR_ATTR_INLINE size_t
jstr_internal_inplace_finalize(jstr_internal_inplace_it_ty *it)
{
	const size_t changed = it->changed;
	*it->sz = JSTR_DIFF(jstr_stpmove_len(it->dst, it->src, JSTR_DIFF(it->end, it->src)), it->base);
	it->phase = JSTR_INPLACE_PHASE_DONE;
	return changed;
}

#endif /* JSTR_INTERNAL_INPLACE_H */
