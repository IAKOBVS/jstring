/* SPDX-License-Identifier: MIT */
/* Copyright (c) 2023-2026 James Tirta Halim <tirtajames45 at gmail dot com> */

#ifndef JSTR_REGEX_H
#	define JSTR_REGEX_H 1

#	include "macros.h"
#	include "struct.h"

JSTR_INTERNAL_BEGIN_DECLS
#	include <regex.h>
#	include <stdio.h>
#	include <stdlib.h>
#	include <string.h>
JSTR_INTERNAL_END_DECLS

#	ifdef JSTR_IMPLEMENTATION
#		undef JSTR_IMPLEMENTATION
#		include "ctype.h"
#		include "stdstring.h"
#		include "builder.h"
#		include "config.h"
#		include "replace.h"
#		include "string.h"
#		include "internal/inplace.h"
#		define JSTR_IMPLEMENTATION 1
#	endif

#	define jstr_re_chkcomp(errcode) jstr_unlikely((errcode) != JSTR_RE_RET_NOERROR)
#	define jstr_re_chkexec(errcode) (jstr_re_chkcomp(errcode) && jstr_unlikely((errcode) != JSTR_RE_RET_NOMATCH))
#	define jstr_re_chk(errcode)     jstr_unlikely((errcode) < 0)

#	define R JSTR_RESTRICT

#	define JSTR_RE_CF_EXTENDED REG_EXTENDED
#	define JSTR_RE_CF_ICASE    REG_ICASE
#	define JSTR_RE_CF_NEWLINE  REG_NEWLINE

#	define JSTR_RE_EF_NOSUB  REG_NOSUB
#	define JSTR_RE_EF_NOTBOL REG_NOTBOL
#	define JSTR_RE_EF_NOTEOL REG_NOTEOL

#	ifdef REG_STARTEND
#		define JSTR_RE_EF_STARTEND REG_STARTEND
#	endif

JSTR_INTERNAL_BEGIN_DECLS

typedef enum {
#	ifdef REG_ENOSYS
	JSTR_RE_RET_ENOSYS = REG_ENOSYS,
#	endif
#	if defined REG_NOERROR
	JSTR_RE_RET_NOERROR = REG_NOERROR,
#	else
	JSTR_RE_RET_NOERROR = 0,
#	endif
#	define JSTR_RE_RET_NOERROR JSTR_RE_RET_NOERROR
	JSTR_RE_RET_NOMATCH = REG_NOMATCH,
#	define JSTR_RE_RET_NOMATCH JSTR_RE_RET_NOMATCH
	JSTR_RE_RET_BADPAT = REG_BADPAT,
#	define JSTR_RE_RET_BADPAT JSTR_RE_RET_BADPAT
	JSTR_RE_RET_ECOLLATE = REG_ECOLLATE,
#	define JSTR_RE_RET_ECOLLATE JSTR_RE_RET_ECOLLATE
	JSTR_RE_RET_ECTYPE = REG_ECTYPE,
#	define JSTR_RE_RET_ECTYPE JSTR_RE_RET_ECTYPE
	JSTR_RE_RET_EESCAPE = REG_EESCAPE,
#	define JSTR_RE_RET_EESCAPE JSTR_RE_RET_EESCAPE
	JSTR_RE_RET_ESUBREG = REG_ESUBREG,
#	define JSTR_RE_RET_ESUBREG JSTR_RE_RET_ESUBREG
	JSTR_RE_RET_EBRACK = REG_EBRACK,
#	define JSTR_RE_RET_EBRACK JSTR_RE_RET_EBRACK
	JSTR_RE_RET_EPAREN = REG_EPAREN,
#	define JSTR_RE_RET_EPAREN JSTR_RE_RET_EPAREN
	JSTR_RE_RET_EBRACE = REG_EBRACE,
#	define JSTR_RE_RET_EBRACE JSTR_RE_RET_EBRACE
	JSTR_RE_RET_BADBR = REG_BADBR,
#	define JSTR_RE_RET_BADBR JSTR_RE_RET_BADBR
	JSTR_RE_RET_ERANGE = REG_ERANGE,
#	define JSTR_RE_RET_ERANGE JSTR_RE_RET_ERANGE
	JSTR_RE_RET_ESPACE = REG_ESPACE,
#	define JSTR_RE_RET_ESPACE JSTR_RE_RET_ESPACE
	JSTR_RE_RET_BADRPT = REG_BADRPT
#	define JSTR_RE_RET_BADRPT JSTR_RE_RET_BADRPT
#	ifdef REG_EEND
	,
	JSTR_RE_RET_EEND = REG_EEND
#		define JSTR_RE_RET_EEND JSTR_RE_RET_EEND
#	endif
#	ifdef REG_ESIZE
	,
	JSTR_RE_RET_ESIZE = REG_ESIZE
#		define JSTR_RE_RET_ESIZE REG_ESIZE
#	endif
#	ifdef REG_ERPAREN
	,
	JSTR_RE_RET_ERPAREN = REG_ERPAREN
#		define JSTR_RE_RET_ERPAREN REG_ERPAREN
#	endif
} jstr_re_ret_ty;

/** Maximum number of match slots used by the backref replace helpers
 *  (backreferences are limited to \0..\9). */
#	define JSTR_RE_NMATCH_MAX 10

#	define JSTR_INTERNAL_RE_ERR_EXEC_HANDLE_LOOP(errcode, do_on_error) \
		if (jstr_likely(errcode == JSTR_RE_RET_NOERROR)) {          \
			;                                                   \
		} else if (errcode == JSTR_RE_RET_NOMATCH) {                \
			break;                                              \
		} else {                                                    \
			do_on_error;                                        \
		}

#	if JSTR_PANIC
#		define JSTR_RE_RETURN_ERR(errcode, preg)               \
			do {                                            \
				jstr_err("%s", "");                     \
				jstr_re_err(errcode, preg, "%s", "\n"); \
				return -(errcode);                      \
			} while (0)
#	else
#		define JSTR_RE_RETURN_ERR(errcode, preg) return -(errcode)
#	endif

/**
 * @brief jstr_internal_re_notbol
 *
 * Determine whether the search position `str + curr_idx` should be treated as
 * "not beginning of line" for anchored (`^`) matching, based on `cflags`
 * (JSTR_RE_CF_NEWLINE).
 *
 * @pre str is non-NULL and curr_idx <= strlen(str); cflags holds
 *      JSTR_RE_CF_* bits from the matching jstr_re_comp call.
 * @param str const char *str Base string (non-NULL).
 * @param curr_idx size_t curr_idx Byte offset of the current search position.
 * @param cflags int cflags Compilation flags (JSTR_RE_CF_*).
 *
 * @return int 0 if beginning of line/string, else JSTR_RE_EF_NOTBOL.
 * @post Returns 0 when str + curr_idx is a line/string start (or the
 *       preceding byte is '\n' under JSTR_RE_CF_NEWLINE), otherwise
 *       JSTR_RE_EF_NOTBOL; nothing is written.
 * @par Side Effects:
 *   None; reads only the objects named in @param and writes nothing except
 *   its return value.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the objects named in @param. Callers must serialize concurrent
 *   mutation of those objects. No allocation, regex calls, or stderr
 *   output, so it introduces no async-signal-safety restriction of its own.
 *
 * @note Internal helper; assumes `str` non-NULL and `curr_idx` in bounds.
 */
JSTR_FUNC_PURE
int
jstr_internal_re_notbol(const char *str, size_t curr_idx, int cflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (curr_idx) {
		if (cflags & JSTR_RE_CF_NEWLINE)
			if (*(str + curr_idx - 1) == '\n')
				return 0;
		return JSTR_RE_EF_NOTBOL;
	}
	return 0;
}
#	else
;
#	endif

/**
 * @brief jstr_internal_re_notbol_inloop
 *
 * In-loop variant of jstr_internal_re_notbol: assumes the search cursor has
 * already advanced; returns NOTBOL unless the preceding byte is a newline and
 * JSTR_RE_CF_NEWLINE is set.
 *
 * @pre str points at the current search position and is non-NULL;
 *      curr_idx is its byte offset from the haystack base; cflags holds
 *      JSTR_RE_CF_* bits.
 * @param str const char *str Pointer at the current search position (non-NULL).
 * @param curr_idx size_t curr_idx Byte offset of the current search position.
 * @param cflags int cflags Compilation flags (JSTR_RE_CF_*).
 *
 * @return int 0 if beginning of line, else JSTR_RE_EF_NOTBOL.
 * @post Returns 0 only when curr_idx > 0, JSTR_RE_CF_NEWLINE is set, and
 *       *(str - 1) == '\n'; otherwise JSTR_RE_EF_NOTBOL. Nothing is
 *       written.
 * @par Side Effects:
 *   None; reads only the objects named in @param and writes nothing except
 *   its return value.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the objects named in @param. Callers must serialize concurrent
 *   mutation of those objects. No allocation, regex calls, or stderr
 *   output, so it introduces no async-signal-safety restriction of its own.
 *
 * @note Internal helper; `str` must be non-NULL.
 */
JSTR_FUNC_PURE
int
jstr_internal_re_notbol_inloop(const char *str, size_t curr_idx, int cflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (cflags & JSTR_RE_CF_NEWLINE && curr_idx > 0)
		if (*(str - 1) == '\n')
			return 0;
	return JSTR_RE_EF_NOTBOL;
}
#	else
;
#	endif

#	define IS_NOTBOL(str, curr_idx, cflags)        jstr_internal_re_notbol(str, curr_idx, cflags)
#	define IS_NOTBOL_INLOOP(str, curr_idx, cflags) jstr_internal_re_notbol_inloop(str, curr_idx, cflags)

typedef regoff_t jstr_re_off_ty;
typedef struct jstr_re_ty {
	regex_t reg;
	int cflags;
} jstr_re_ty;

#	ifdef JSTR_IMPLEMENTATION
/**
 * @brief jstr_internal_re_inplace_scan_guard
 *
 * Report whether an in-place regex scan reached the end of its window
 * and whether the current match ended exactly at that boundary.
 *
 * @pre it and matched_at_end are non-NULL and it was initialized by
 *      jstr_internal_inplace_init.
 * @param it In-place iterator whose src_e/end/base/prev_end fields are read.
 * @param matched_at_end Non-NULL output receiving the at-end flag.
 * @return int Non-zero to break the scan loop; zero to continue.
 * @post *matched_at_end is set to (it->src_e == it->end); no other object
 *       is modified.
 * @par Side Effects:
 *   Writes only *matched_at_end; no allocation, regex calls, or I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns it and matched_at_end. Callers must serialize concurrent access
 *   to those objects. No allocation, regex calls, or stderr output, so it
 *   introduces no async-signal-safety restriction of its own.
 *
 * @note Internal helper; not part of the public jstr API.
 */
/**
 * @brief jstr_internal_re_inplace_scan_guard: decide whether an in-place
 *   regex scan should stop.
 *
 * @details Computes (it->src_e == it->end), stores that flag in
 *   *matched_at_end, and returns a break signal when the scan reached the end
 *   after a previous match already ended there, or the source cursor moved
 *   past the window end.
 *
 * @pre it and matched_at_end are non-NULL and it was initialized by
 *   jstr_internal_inplace_init.
 * @param it In-place iterator whose src_e, end, base, and prev_end fields
 *   are read.
 * @param matched_at_end Non-NULL output receiving the at-end flag.
 * @return Non-zero to break the scan loop; zero to continue.
 * @post *matched_at_end holds (it->src_e == it->end); no other object is
 *   modified.
 * @par Side Effects:
 *   Writes only *matched_at_end; no allocation, regex call, or I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns
 *   it and matched_at_end. No allocation, regex calls, or stderr output, so
 *   it introduces no async-signal-safety restriction of its own.
 * @anchor spec_jstr_internal_re_inplace_scan_guard
 * @note prev_end records where the previous match ended, so a zero-length
 *   match at the end does not repeat the previous match there.
 */
static JSTR_ATTR_INLINE int
jstr_internal_re_inplace_scan_guard(const jstr_internal_inplace_it_ty *it, int *matched_at_end)
{
	const int mae = (it->src_e == it->end);
	*matched_at_end = mae;
	return mae ? it->prev_end == JSTR_DIFF(it->end, it->base) : (it->src_e > it->end); /* 1 => break */
}

/**
 * @brief jstr_internal_re_inplace_eflags
 *
 * Combine caller execution flags with the NOTBOL flag appropriate for
 * the iterator's current source position.
 *
 * @pre it, s, and preg are non-NULL; preg->cflags was set by a successful
 *      jstr_re_comp; s is the base of the buffer backing it.
 * @param it In-place iterator whose src_e field supplies the offset.
 * @param s Base of the haystack buffer.
 * @param preg Compiled regex whose cflags select newline-aware NOTBOL.
 * @param eflags Caller-supplied execution flags.
 * @return int eflags ORed with IS_NOTBOL(s, offset, preg->cflags).
 * @post No caller-owned object is modified; ownership stays with the
 *       caller.
 * @par Side Effects:
 *   None; reads it, s, and preg->cflags and writes nothing except its
 *   return value.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns it, s, and preg. Callers must serialize concurrent mutation of
 *   those objects. No allocation, regex calls, or stderr output, so it
 *   introduces no async-signal-safety restriction of its own.
 *
 * @note Internal helper; not part of the public jstr API.
 */
/**
 * @brief jstr_internal_re_inplace_eflags: combine execution flags with
 *   NOTBOL.
 *
 * @details Returns eflags ORed with IS_NOTBOL(s, JSTR_DIFF(it->src_e, s),
 *   preg->cflags), so a scan that no longer starts at the buffer beginning
 *   reports a non-beginning-of-line condition.
 *
 * @pre it, s, and preg are non-NULL, preg->cflags came from a successful
 *   jstr_re_comp, and s is the base of the buffer backing it.
 * @param it In-place iterator whose src_e supplies the byte offset.
 * @param s Base address of the haystack buffer.
 * @param preg Compiled regex whose cflags select newline-aware NOTBOL.
 * @param eflags Callers original execution flags.
 * @return The caller flags ORed with the computed NOTBOL condition.
 * @post No caller-owned object is modified; ownership stays with the caller.
 * @par Side Effects:
 *   None; the helper reads it, s, and preg->cflags and writes only its return
 *   value.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns
 *   it, s, and preg. No allocation, regex calls, or stderr output, so it
 *   introduces no async-signal-safety restriction of its own.
 * @anchor spec_jstr_internal_re_inplace_eflags
 * @note The offset is measured from s to it->src_e, so the NOTBOL decision
 *   follows the iterator rather than the original buffer start.
 */
static JSTR_ATTR_INLINE int
jstr_internal_re_inplace_eflags(const jstr_internal_inplace_it_ty *it, const char *s, const jstr_re_ty *preg, int eflags)
{
	return eflags | IS_NOTBOL(s, JSTR_DIFF(it->src_e, s), preg->cflags);
}

#	endif

/**
 * @brief jstr_re_free
 *
 * Release resources held by a compiled regex (`regfree`). The object may be
 * reused after recompilation.
 *
 * @pre preg is non-NULL and points to a regex successfully compiled by
 *      jstr_re_comp that has not already been freed.
 * @param preg jstr_re_ty *preg Compiled regex (non-NULL).
 * @post The regex resources owned by preg->reg are released; preg has no
 *       return value and must not be used for execution until it is
 *       recompiled.
 * @par Side Effects:
 *   Calls regfree on &preg->reg, releasing the resources allocated by
 *   regcomp; there is no stderr output and no process exit.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg. Callers must serialize concurrent access to a shared preg
 *   because regfree racing with regexec is unsafe. Not async-signal-safe
 *   (regfree).
 *
 *
 * @note `preg` must be non-NULL; passing an uninitialized object is undefined.
 */
JSTR_FUNC_VOID
void
jstr_re_free(jstr_re_ty *preg) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	regfree(&preg->reg);
}
#	else
;
#	endif

#	ifdef JSTR_IMPLEMENTATION

/**
 * @brief jstr_re_verr
 *
 * Print a POSIX regex error message to stderr using `regerror` and a
 * caller-supplied format string. Returns 0 on success, -1 on I/O failure.
 *
 * @pre errcode is a POSIX regex error code; preg and fmt are non-NULL;
 *      args is a valid va_list positioned at the first format argument.
 * @param errcode jstr_re_ret_ty errcode Regex error code.
 * @param preg const jstr_re_ty *preg Compiled regex (non-NULL).
 * @param fmt const char *fmt printf-style format string (non-NULL).
 * @param args va_list args Variadic argument list.
 *
 * @return int 0 on success, -1 on I/O failure.
 * @post Returns 0 after the formatted message was written to stderr, or
 *       -1 on I/O failure; no caller-owned object is modified.
 * @par Side Effects:
 *   Calls regerror into a 128-byte stack buffer and writes the POSIX
 *   regex prefix plus the formatted message to stderr with fprintf and
 *   vfprintf; there is no allocation or process exit. errno may be set
 *   by stdio or regerror.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg and fmt. Callers should serialize stderr writes so messages
 *   stay coherent; stdio locks the stream per call but interleaved output
 *   may still mix. Not async-signal-safe (fprintf/vfprintf/regerror).
 *
 * @note Internal helper; `preg` and `fmt` must be non-NULL.
 */
/**
 * @brief jstr_re_verr: print a POSIX regex error to stderr.
 *
 * @details Calls regerror into a 128-byte stack buffer, writes the POSIX
 *   regex prefix with fprintf, then writes the caller-supplied message with
 *   vfprintf. Returns 0 only when both writes succeed.
 *
 * @pre errcode is a POSIX regex error code, preg and fmt are non-NULL, and
 *   args is a va_list positioned at the first format argument.
 * @param errcode Regex error code passed to regerror.
 * @param preg Compiled regex whose error text is rendered.
 * @param fmt printf-style format string for the caller message.
 * @param args Variadic argument list consumed by vfprintf.
 * @return 0 on success; -1 when either stdio write fails.
 * @post The formatted message has been written to stderr on success, or not
 *   at all on an early failure; no caller-owned object is modified.
 * @par Side Effects:
 *   Calls regerror into a stack buffer and writes to stderr with fprintf and
 *   vfprintf; errno may be set by stdio or regerror. No allocation or process
 *   exit.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller owns
 *   preg and fmt. Stdio locks the stream per call, but callers should
 *   serialize stderr writes to avoid interleaved output. Not
 *   async-signal-safe.
 * @anchor spec_jstr_re_verr
 * @note A negative prefix write aborts immediately; a zero or negative
 *   vfprintf result is also reported as -1.
 */
JSTR_FUNC_VOID
JSTR_ATTR_COLD
JSTR_ATTR_NOINLINE
static int
jstr_re_verr(jstr_re_ret_ty errcode, const jstr_re_ty *preg, const char *fmt, va_list args) JSTR_NOEXCEPT
{
	char buf[128];
	regerror(errcode, &preg->reg, buf, sizeof(buf));
	int ret;
	ret = fprintf(stderr, "POSIX regex error (%d): %s: ", errcode, buf);
	if (ret < 0)
		return -1;
	ret = vfprintf(stderr, fmt, args);
	return ret > 0 ? 0 : -1;
}
#	endif

/**
 * @brief jstr_re_err
 *
 * Print a POSIX regex error message to stderr. Returns 0 on success, -1 on
 * failure. Does not terminate the process.
 *
 * @pre preg and fmt are non-NULL; errcode is a POSIX regex error code;
 *      the variadic arguments match the printf-style fmt.
 * @param errcode jstr_re_ret_ty errcode Regex error code.
 * @param preg const jstr_re_ty *preg Compiled regex (non-NULL).
 * @param fmt const char *R fmt printf-style format string (non-NULL).
 * @param ... Variadic arguments for `fmt`.
 *
 * @return int 0 on success, -1 on I/O failure.
 * @post Returns 0 when the message was written to stderr, -1 on I/O
 *       failure; the process is not terminated and no caller-owned
 *       object is modified.
 * @par Side Effects:
 *   Forwards to jstr_re_verr, which calls regerror and writes the
 *   formatted message to stderr via fprintf/vfprintf. No allocation
 *   and no process exit; errno may be set by stdio.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg and fmt. Callers should serialize stderr writes so messages
 *   stay coherent; stdio locks the stream per call but interleaved output
 *   may still mix. Not async-signal-safe (fprintf/vfprintf/regerror).
 *
 * @note `preg` and `fmt` must be non-NULL.
 */
JSTR_FUNC_VOID
JSTR_ATTR_COLD
JSTR_ATTR_NOINLINE
JSTR_ATTR_FORMAT(printf, 3, 4)
int
jstr_re_err(jstr_re_ret_ty errcode, const jstr_re_ty *R preg, const char *R fmt, ...) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	va_list args;
	va_start(args, fmt);
	const int ret = jstr_re_verr(errcode, preg, fmt, args);
	va_end(args);
	return ret < 0 ? -1 : 0;
}
#	else
;
#	endif

/**
 * @brief jstr_re_errdie
 *
 * Print a POSIX regex error message to stderr and terminate the process with
 * EXIT_FAILURE. Does not return.
 *
 * @pre preg and fmt are non-NULL; errcode is a POSIX regex error code;
 *      the variadic arguments match the printf-style fmt.
 * @param errcode jstr_re_ret_ty errcode Regex error code.
 * @param preg const jstr_re_ty *preg Compiled regex (non-NULL).
 * @param fmt const char *R fmt printf-style format string (non-NULL).
 * @param ... Variadic arguments for `fmt`.
 * @post Does not return: the diagnostic is written to stderr and the
 *       process exits with EXIT_FAILURE. No caller-owned object is
 *       otherwise modified.
 * @par Side Effects:
 *   Forwards to jstr_re_verr (regerror into a stack buffer plus
 *   fprintf/vfprintf writes to stderr), then calls exit(EXIT_FAILURE),
 *   which flushes stdio buffers and terminates the process.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; any thread may call it, but
 *   it terminates the entire process rather than returning to its caller.
 *   Callers should serialize stderr writes so messages stay coherent.
 *   Not async-signal-safe (fprintf/vfprintf/regerror/exit).
 *
 *
 * @note `preg` and `fmt` must be non-NULL.
 */
JSTR_FUNC_VOID
JSTR_ATTR_COLD
JSTR_ATTR_NOINLINE
JSTR_ATTR_FORMAT(printf, 3, 4)
void
jstr_re_errdie(jstr_re_ret_ty errcode, const jstr_re_ty *R preg, const char *R fmt, ...) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	va_list args;
	va_start(args, fmt);
	jstr_re_verr(errcode, preg, fmt, args);
	va_end(args);
	exit(EXIT_FAILURE);
}
#	else
;
#	endif

/**
 * @brief jstr_re_comp
 *
 * Compile a POSIX regular expression pattern into `preg`. Stores `cflags`.
 * Under JSTR_PANIC, compilation errors are printed and abort. Returns the
 * regcomp result code (0 on success).
 *
 * @pre preg and ptn are non-NULL and writable/readable respectively;
 *      ptn must be NUL-terminated; preg must point to storage that can
 *      hold a regex_t and must not already hold a live compiled regex.
 * @param preg jstr_re_ty *R preg Destination compiled regex (non-NULL).
 * @param ptn const char *R ptn NUL-terminated pattern string (non-NULL).
 * @param cflags int cflags Compilation flags (JSTR_RE_CF_* / REG_*).
 *
 * @return jstr_re_ret_ty 0 (JSTR_RE_RET_NOERROR) on success, error code otherwise.
 * @post On success preg->cflags holds cflags and preg->reg holds the
 *       compiled regex, with return JSTR_RE_RET_NOERROR (0). On failure
 *       preg->cflags still holds cflags but preg->reg is not compiled
 *       and must not be executed until a successful recompilation;
 *       the regcomp error code is returned.
 * @par Side Effects:
 *   Writes preg->cflags and preg->reg and calls regcomp, which allocates
 *   resources owned by preg. Under JSTR_PANIC a failure is printed to
 *   stderr through jstr_re_errdie and the process exits with
 *   EXIT_FAILURE; errno may be set by regcomp/malloc.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg and ptn. Callers must serialize concurrent access to a
 *   shared preg; compiling into a regex_t while another thread executes
 *   it is unsafe. Not async-signal-safe (regcomp/malloc); the JSTR_PANIC
 *   error path exits the process.
 *
 * @note `preg` and `ptn` must be non-NULL.
 */
JSTR_FUNC
jstr_re_ret_ty
jstr_re_comp(jstr_re_ty *R preg, const char *R ptn, int cflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	preg->cflags = cflags;
#		if JSTR_PANIC
	const jstr_re_ret_ty ret = (jstr_re_ret_ty)regcomp(&preg->reg, ptn, cflags);
	if (jstr_unlikely(ret != JSTR_RE_RET_NOERROR) && ret != JSTR_RE_RET_NOMATCH)
		jstr_re_errdie(ret, preg, "regcomp(preg, pattern: \"%s\", cflags: %d) failed\n", ptn ? ptn : "(null)", cflags);
	return ret;
#		else
	return (jstr_re_ret_ty)regcomp(&preg->reg, ptn, cflags);
#		endif
}
#	else
;
#	endif

#	ifdef JSTR_IMPLEMENTATION
#		define JSTR_IMPLEMENTATION 1
#	endif

/**
 * @brief jstr_re_exec
 *
 * Execute a compiled regex against NUL-terminated string `s`, optionally
 * filling up to `nmatch` entries in `pmatch`. `pmatch` may be NULL when
 * `nmatch` is 0. Returns match/no-match/error code.
 *
 * @pre preg and s are non-NULL, preg was compiled by a successful
 *      jstr_re_comp, and s is NUL-terminated. pmatch may be NULL only
 *      when nmatch == 0; otherwise it must hold nmatch writable
 *      regmatch_t entries.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s const char *R s NUL-terminated haystack (non-NULL).
 * @param nmatch size_t nmatch Number of regmatch_t slots available.
 * @param pmatch regmatch_t *R pmatch Match result array (may be NULL if nmatch == 0).
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_ret_ty JSTR_RE_RET_NOERROR on match, JSTR_RE_RET_NOMATCH, or error code.
 * @post On a match returns JSTR_RE_RET_NOERROR and fills
 *       pmatch[0..nmatch-1], with pmatch[0] holding the rm_so/rm_eo byte
 *       offsets of the first match; returns JSTR_RE_RET_NOMATCH or a
 *       typed error code otherwise. No caller-owned object is modified.
 * @par Side Effects:
 *   Calls regexec on &preg->reg; on a match writes pmatch[0..nmatch-1]. No
 *   allocation or I/O in the normal path; errno may be set by regexec.
 *   Under JSTR_PANIC an error is printed to stderr through jstr_re_errdie
 *   and the process exits with EXIT_FAILURE.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg, s, and pmatch named in @param. Callers must serialize
 *   concurrent regexec calls on a shared preg because regexec on the same
 *   regex_t is not safe in all libc implementations. Not async-signal-safe
 *   (regexec); the JSTR_PANIC error path exits the process.
 *
 * @note `preg` and `s` must be non-NULL; `pmatch` must be non-NULL if nmatch > 0.
 */
JSTR_NONNULL((1))
JSTR_NONNULL((2))
JSTR_ATTR_WARN_UNUSED
JSTR_FUNC_MAY_NULL
JSTR_ATTR_NOTHROW
jstr_re_ret_ty
jstr_re_exec(const jstr_re_ty *R preg, const char *R s, size_t nmatch, regmatch_t *R pmatch, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		if JSTR_PANIC
	const jstr_re_ret_ty ret = (jstr_re_ret_ty)regexec(&preg->reg, s, nmatch, pmatch, eflags);
	if (jstr_unlikely(ret != JSTR_RE_RET_NOERROR) && ret != JSTR_RE_RET_NOMATCH)
		jstr_re_errdie(ret, preg, "regexec(preg, string: \"%.128s\", nmatch: %zu, pmatch, cflags: %d) failed\n", s ? s : "(null)", nmatch, eflags);
	return ret;
#		else
	return (jstr_re_ret_ty)regexec(&preg->reg, s, nmatch, pmatch, eflags);
#		endif
}
#	else
;
#	endif

/**
 * @brief jstr_re_exec_len
 *
 * Like jstr_re_exec but bounds the match to `sz` bytes using REG_STARTEND
 * (when available). Handles empty haystacks safely.
 *
 * @pre preg and s are non-NULL and preg was compiled by jstr_re_comp; sz
 *      is the byte length of the window. pmatch may be NULL only when
 *      nmatch == 0.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s const char *R s Buffer (non-NULL, not necessarily NUL-terminated within sz).
 *                   When sz == 0 the window is empty and s is not read.
 * @param sz size_t sz Length in bytes of `s`.
 * @param nmatch size_t nmatch Number of regmatch_t slots.
 * @param pmatch regmatch_t *R pmatch Match result array (may be NULL if nmatch == 0).
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_ret_ty JSTR_RE_RET_NOERROR on match, JSTR_RE_RET_NOMATCH, or error code.
 * @post On a match returns JSTR_RE_RET_NOERROR and writes the match
 *       offsets into pmatch[0..nout-1], with pmatch[0] holding rm_so/
 *       rm_eo for the first match; returns JSTR_RE_RET_NOMATCH or a
 *       typed error code otherwise. No caller-owned object is modified.
 * @par Side Effects:
 *   Calls regexec on &preg->reg, using a local REG_STARTEND window in
 *   pmatch[0] when available; writes pmatch[0..nout-1] on a match. No
 *   allocation or I/O; errno may be set by regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg, s, and pmatch named in @param. Callers must serialize
 *   concurrent regexec calls on a shared preg because regexec on the same
 *   regex_t is not safe in all libc implementations. Not async-signal-safe
 *   (regexec).
 *
 * @note `preg` and `s` must be non-NULL.
 */
JSTR_FUNC
jstr_re_ret_ty
jstr_re_exec_len(const jstr_re_ty *R preg, const char *R s, size_t sz, size_t nmatch, regmatch_t *R pmatch, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
#		ifdef JSTR_RE_EF_STARTEND
	/* A zero-width REG_STARTEND window makes glibc return NOMATCH even for
	 * epsilon-matching patterns (".*"). Match the NUL-terminated string
	 * without STARTEND instead; S always points at a terminated buffer. */
	if (jstr_unlikely(sz == 0)) {
		/* eflags may carry REG_STARTEND (set by callers like
		 * jstr_re_match_len) but there is no pmatch window to scope the
		 * match to. A stale/uninitialized pmatch would make glibc read
		 * bogus rm_so/rm_eo bounds (SEGV on empty haystacks). Match the
		 * empty string with STARTEND cleared: matching `s` itself would
		 * let a pattern match outside the zero-length window. */
		return (jstr_re_ret_ty)regexec(&preg->reg, "", nmatch, pmatch, eflags & ~JSTR_RE_EF_STARTEND);
	}
	/* REG_STARTEND takes its window from pmatch[0], so a local window is
	 * required whenever the caller asked for no match slots (the API
	 * documents pmatch as NULL when nmatch == 0). */
	regmatch_t local;
	regmatch_t *m = (nmatch == 0 || pmatch == NULL) ? &local : pmatch;
	const size_t nout = (nmatch == 0 || pmatch == NULL) ? 1 : nmatch;
	m->rm_so = 0;
	m->rm_eo = sz;
#		endif
#		ifdef JSTR_RE_EF_STARTEND
	return (jstr_re_ret_ty)regexec(&preg->reg, s, nout, m, eflags | JSTR_RE_EF_STARTEND);
#		else
	(void)sz;
	return (jstr_re_ret_ty)regexec(&preg->reg, s, nmatch, pmatch, eflags);
#		endif
}
#	else
;
#	endif

#	ifdef JSTR_IMPLEMENTATION
/* Advance the in-place scan to the next regex match: applies the scan guard,
 * derives the per-position eflags, and executes from src_e. A zero-length
 * match immediately after a non-empty one is skipped by advancing one byte
 * (POSIX sed semantics). Returns a regexec status (JSTR_RE_RET_NOMATCH when
 * the guard ends the scan), and on a match writes matched_at_end and the
 * match length. */
static JSTR_ATTR_INLINE int
jstr_internal_re_inplace_search(const jstr_re_ty *preg, jstr_internal_inplace_it_ty *it, const char *s, int eflags, size_t nmatch, regmatch_t *rm, int *matched_at_end, size_t *find_len)
{
	*find_len = 0;
	for (;;) {
		if (jstr_internal_re_inplace_scan_guard(it, matched_at_end))
			return JSTR_RE_RET_NOMATCH;
		const int ret = (int)jstr_re_exec_len(preg, it->src_e, JSTR_DIFF(it->end, it->src_e), nmatch, rm, jstr_internal_re_inplace_eflags(it, s, preg, eflags));
		if (ret != JSTR_RE_RET_NOERROR)
			return ret;
		const size_t len = (size_t)(rm[0].rm_eo - rm[0].rm_so);
		/* An empty match adjacent to the previous non-empty match is not
		 * counted; the byte is carried by the next prefix or the tail. */
		if (len == 0 && rm[0].rm_so == 0 && it->prev_end == JSTR_DIFF(it->src_e, it->base)) {
			JSTR_ASSERT_DEBUG(it->src_e < it->end, "re search: empty match at end after a non-empty match.");
			++it->src_e;
			continue;
		}
		*find_len = len;
		return ret;
	}
}
#	endif

/**
 * @brief jstr_re_match
 *
 * Check whether the entire (or anchored) pattern matches string `s`.
 * Returns regexec result code.
 *
 * @pre preg and s are non-NULL, s is NUL-terminated, and preg was
 *      compiled by a successful jstr_re_comp.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s const char *R s NUL-terminated haystack (non-NULL).
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_ret_ty JSTR_RE_RET_NOERROR on match, JSTR_RE_RET_NOMATCH, or error code.
 * @post On a match returns JSTR_RE_RET_NOERROR and no match slots are
 *       requested, so no pmatch output is written; returns
 *       JSTR_RE_RET_NOMATCH or a typed error code otherwise.
 *       No caller-owned object is modified.
 * @par Side Effects:
 *   Calls regexec only through jstr_re_exec with no match slots requested.
 *   No allocation or I/O; errno may be set by regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg, s, and pmatch named in @param. Callers must serialize
 *   concurrent regexec calls on a shared preg because regexec on the same
 *   regex_t is not safe in all libc implementations. Not async-signal-safe
 *   (regexec).
 *
 * @note `preg` and `s` must be non-NULL.
 */
JSTR_FUNC_PURE
jstr_re_ret_ty
jstr_re_match(const jstr_re_ty *R preg, const char *R s, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_exec(preg, s, 0, NULL, eflags);
}
#	else
;
#	endif

/**
 * @brief jstr_re_search
 *
 * Search for the first match of the pattern in NUL-terminated string `s`,
 * storing the match offset in `pmatch`. Returns regexec result code.
 *
 * @pre preg, s, and pmatch are non-NULL; s is NUL-terminated and preg was
 *      compiled by a successful jstr_re_comp.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s const char *R s NUL-terminated haystack (non-NULL).
 * @param pmatch regmatch_t *R pmatch Match result (non-NULL).
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_ret_ty JSTR_RE_RET_NOERROR on match, JSTR_RE_RET_NOMATCH, or error code.
 * @post On a match returns JSTR_RE_RET_NOERROR and pmatch[0] holds the
 *       rm_so/rm_eo byte offsets of the first match; returns
 *       JSTR_RE_RET_NOMATCH or a typed error code otherwise. No
 *       caller-owned object is modified.
 * @par Side Effects:
 *   Calls regexec only through jstr_re_exec; writes pmatch on a successful
 *   match. No allocation or I/O; errno may be set by regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg, s, and pmatch named in @param. Callers must serialize
 *   concurrent regexec calls on a shared preg because regexec on the same
 *   regex_t is not safe in all libc implementations. Not async-signal-safe
 *   (regexec).
 *
 * @note `preg`, `s`, and `pmatch` must be non-NULL.
 */
JSTR_FUNC
jstr_re_ret_ty
jstr_re_search(const jstr_re_ty *R preg, const char *R s, regmatch_t *R pmatch, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_exec(preg, s, 1, pmatch, eflags);
}
#	else
;
#	endif

/**
 * @brief jstr_re_search_len
 *
 * Search for the first match within the first `sz` bytes of `s`, storing the
 * match offset in `pmatch`.
 *
 * @pre preg, s, and pmatch are non-NULL; sz is the number of bytes to
 *      search and s is NUL-terminated when sz == 0; preg was compiled by
 *      a successful jstr_re_comp.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s const char *R s Buffer (non-NULL).
 * @param sz size_t sz Length in bytes of `s`.
 * @param pmatch regmatch_t *R pmatch Match result (non-NULL).
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_ret_ty JSTR_RE_RET_NOERROR on match, JSTR_RE_RET_NOMATCH, or error code.
 * @post On a match returns JSTR_RE_RET_NOERROR and pmatch[0] holds the
 *       rm_so/rm_eo byte offsets of the first match; returns
 *       JSTR_RE_RET_NOMATCH or a typed error code otherwise. No
 *       caller-owned object is modified.
 * @par Side Effects:
 *   Calls regexec only through jstr_re_exec_len; writes pmatch on a
 *   successful match. No allocation or I/O; errno may be set by regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg, s, and pmatch named in @param. Callers must serialize
 *   concurrent regexec calls on a shared preg because regexec on the same
 *   regex_t is not safe in all libc implementations. Not async-signal-safe
 *   (regexec).
 *
 * @note `preg`, `s`, and `pmatch` must be non-NULL.
 */
JSTR_FUNC
jstr_re_ret_ty
jstr_re_search_len(const jstr_re_ty *R preg, const char *R s, size_t sz, regmatch_t *R pmatch, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_exec_len(preg, s, sz, 1, pmatch, eflags);
}
#	else
;
#	endif

/**
 * @brief jstr_re_match_len
 *
 * Check whether the pattern matches the first `sz` bytes of `s`.
 *
 * @pre preg and s are non-NULL; sz is the number of bytes to match and s
 *      is NUL-terminated when sz == 0; preg was compiled by a successful
 *      jstr_re_comp.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s const char *R s Buffer (non-NULL).
 * @param sz size_t sz Length in bytes of `s`.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_ret_ty JSTR_RE_RET_NOERROR on match, JSTR_RE_RET_NOMATCH, or error code.
 * @post On a match returns JSTR_RE_RET_NOERROR with the offsets held in a
 *       local regmatch_t passed to jstr_re_exec_len, so no caller-visible
 *       match output is written; otherwise returns JSTR_RE_RET_NOMATCH
 *       or a typed error code. No caller-owned object is modified.
 * @par Side Effects:
 *   Calls regexec only through jstr_re_exec_len with a local regmatch_t
 *   window. No allocation or caller-visible match output; no I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns preg, s, and pmatch named in @param. Callers must serialize
 *   concurrent regexec calls on a shared preg because regexec on the same
 *   regex_t is not safe in all libc implementations. Not async-signal-safe
 *   (regexec).
 *
 * @note `preg` and `s` must be non-NULL.
 */
JSTR_FUNC_PURE
jstr_re_ret_ty
jstr_re_match_len(const jstr_re_ty *R preg, const char *R s, size_t sz, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	regmatch_t rm;
#	ifdef JSTR_RE_EF_STARTEND
	return jstr_re_exec_len(preg, s, sz, 0, &rm, eflags | JSTR_RE_EF_STARTEND);
#	else
	return jstr_re_exec_len(preg, s, sz, 0, &rm, eflags);
#	endif
}
#	else
;
#	endif

/**
 * @brief jstr_re_rm_from_exec
 *
 * Remove the first regex match starting at `start_idx` from the in-place
 * string `*s` of length `*sz` with capacity `*cap`, updating `*sz`. Returns 1
 * if removed, 0 if no match, negative error code on failure. Do not use
 * anchored patterns (`^`/`$`); use jstr_re_rm_exec instead.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz and *cap > *sz (asserted on the delegation path);
 *      preg was compiled by a successful jstr_re_comp.
 *      start_idx <= *sz, with start_idx == *sz allowed only when *sz ==
 *      0; do not use anchored patterns (^/$) because matching starts at
 *      *s + start_idx. *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_off_ty 1 if removed, 0 if no match, negative on error.
 * @post On a match returns 1 and *sz is reduced by the matched byte count;
 *       on no match returns 0 and leaves *s, *sz, and *cap unchanged. On
 *       error returns a negative code; *s, *sz and *cap may already reflect
 *       reallocation and partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_search_len and removes the matched range
 *   with jstr_rmat_len_p (an in-place jstr_strmove_len shift that updates
 *   *sz); *cap is read but not changed. Under JSTR_PANIC an error is
 *   printed to stderr via jstr_re_err and the process exits; errno may be
 *   set by regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL; assumes `*cap > *sz`.
 *       `start_idx` must be <= `*sz` (with empty-string exception).
 */
JSTR_FUNC_VOID
jstr_re_off_ty
jstr_re_rm_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	/* Allow start_idx == 0 when *sz == 0 to handle empty string haystacks. */
	if (jstr_unlikely(start_idx > *sz || (start_idx == *sz && start_idx != 0)))
		return 0;
	JSTR_ASSERT_DEBUG(strlen(*s) == *sz, "re_rm_from_exec: size does not match strlen.");
	JSTR_ASSERT_DEBUG(*cap > *sz, "re_rm_from_exec: capacity does not exceed size.");
	regmatch_t rm;
	int ret = jstr_re_search_len(preg, *s + start_idx, *sz - start_idx, &rm, eflags | IS_NOTBOL(*s, start_idx, preg->cflags));
	if (jstr_likely(ret == JSTR_RE_RET_NOERROR)) {
		*sz = JSTR_DIFF(jstr_rmat_len_p(*s, *sz, start_idx + (size_t)rm.rm_so, (size_t)(rm.rm_eo - rm.rm_so)), *s);
		return 1;
	} else if (ret == JSTR_RE_RET_NOMATCH) {
		return 0;
	}
	JSTR_RE_RETURN_ERR(ret, preg);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rm_exec
 *
 * Remove the first regex match from the entire string. Equivalent to
 * jstr_re_rm_from_exec with start_idx = 0.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz and *cap > *sz (asserted on the delegation path);
 *      preg was compiled by a successful jstr_re_comp.
 *      Matching starts at offset 0, so anchored patterns are unsupported.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_off_ty 1 if removed, 0 if no match, negative on error.
 * @post On a match returns 1 and *sz is reduced by the matched byte count;
 *       on no match returns 0 and leaves *s, *sz, and *cap unchanged. On
 *       error returns a negative code; *s, *sz and *cap may already reflect
 *       reallocation and partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_rm_from_exec, which delegates to
 *   jstr_re_search_len, and removes the matched range
 *   with jstr_rmat_len_p (an in-place jstr_strmove_len shift that updates
 *   *sz); *cap is read but not changed. Under JSTR_PANIC an error is
 *   printed to stderr via jstr_re_err and the process exits; errno may be
 *   set by regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC_VOID
jstr_re_off_ty
jstr_re_rm_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rm_from_exec(preg, s, sz, cap, 0, eflags);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rmn_from_exec
 *
 * Remove up to `n` regex matches starting at `start_idx` from the in-place
 * string, updating `*sz`. Returns number removed, negative on error. Do not use
 * anchored patterns.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz and *cap > *sz (asserted on the delegation path);
 *      preg was compiled by a successful jstr_re_comp.
 *      start_idx <= *sz, with start_idx == *sz allowed only when *sz ==
 *      0; n == 0 returns 0 without touching the outputs. Do not use
 *      anchored patterns (^/$) because matching starts at start_idx.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param n size_t n Maximum number of matches to remove (0 returns 0).
 *
 * @return jstr_re_off_ty Number of matches removed (0 if none), or negative on error.
 * @post On success returns the number of matches removed (0 if none) and
 *       *sz holds the final length; *s may have been reallocated and *cap
 *       updated. On error returns a negative code; *s, *sz and *cap may already
 *       reflect reallocation and partial in-place edits; there is no
 *       rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_search_len (or jstr_re_rm_from_exec when
 *   n == 1) and removes matches with the in-place iterator
 *   (jstr_internal_inplace_init/stage/commit_manual/finalize), performing
 *   in-place jstr_strmove_len/jstr_mempmove shifts and updating *sz and
 *   *cap; jstr_reserve may reallocate *s. Under JSTR_PANIC an error is
 *   printed to stderr via jstr_re_err and the process exits; errno may be
 *   set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL; `n == 0` returns 0.
 */
JSTR_FUNC_VOID
jstr_re_off_ty
jstr_re_rmn_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, int eflags, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	/* Allow start_idx == 0 when *sz == 0 to handle empty string haystacks. */
	if (jstr_unlikely(start_idx > *sz || (start_idx == *sz && start_idx != 0)))
		return 0;
	regmatch_t rm;
	jstr_internal_inplace_it_ty it;
	jstr_internal_inplace_init(&it, *s, sz, start_idx, n, JSTR_INPLACE_ZERO_ADVANCE);
	if (jstr_unlikely(n == 0))
		return 0;
	if (jstr_unlikely(*sz == 0))
		jstr_internal_inplace_allow_one_empty(&it);
	if (n == 1)
		return jstr_re_rm_from_exec(preg, s, sz, cap, start_idx, eflags);
	for (;;) {
		int matched_at_end;
		size_t find_len;
		const int ret = jstr_internal_re_inplace_search(preg, &it, *s, eflags, 1, &rm, &matched_at_end, &find_len);
		if (jstr_likely(ret == JSTR_RE_RET_NOERROR)) {
			jstr_internal_inplace_stage(&it, it.src_e + rm.rm_so, find_len);
			const int budget = jstr_internal_inplace_commit_manual_consumed(&it, 0, 1);
			if (matched_at_end || !budget)
				break;
		} else if (ret == JSTR_RE_RET_NOMATCH) {
			break;
		} else {
			JSTR_RE_RETURN_ERR(ret, preg);
		}
	}
	return (jstr_re_off_ty)jstr_internal_inplace_finalize(&it);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rmn_exec
 *
 * Remove up to `n` regex matches from the entire string. Equivalent to
 * jstr_re_rmn_from_exec with start_idx = 0.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz and *cap > *sz (asserted on the delegation path);
 *      preg was compiled by a successful jstr_re_comp.
 *      n == 0 returns 0 without touching the outputs; matching starts
 *      at offset 0, so anchored patterns are unsupported. *s may be
 *      reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param n size_t n Maximum number of matches to remove.
 *
 * @return jstr_re_off_ty Number of matches removed (0 if none), or negative on error.
 * @post On success returns the number of matches removed (0 if none) and
 *       *sz holds the final length; *s may have been reallocated and *cap
 *       updated. On error returns a negative code; *s, *sz and *cap may already
 *       reflect reallocation and partial in-place edits; there is no
 *       rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_search_len (or jstr_re_rmn_from_exec when
 *   n == 1) and removes matches with the in-place iterator
 *   (jstr_internal_inplace_init/stage/commit_manual/finalize), performing
 *   in-place jstr_strmove_len/jstr_mempmove shifts and updating *sz and
 *   *cap; jstr_reserve may reallocate *s. Under JSTR_PANIC an error is
 *   printed to stderr via jstr_re_err and the process exits; errno may be
 *   set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC_VOID
jstr_re_off_ty
jstr_re_rmn_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, int eflags, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rmn_from_exec(preg, s, sz, cap, 0, eflags, n);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rmall_exec
 *
 * Remove all regex matches from the entire string. Equivalent to
 * jstr_re_rmn_exec with n = SIZE_MAX.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz and *cap > *sz (asserted on the delegation path);
 *      preg was compiled by a successful jstr_re_comp.
 *      The removal limit is SIZE_MAX and matching starts at offset 0,
 *      so anchored patterns are unsupported. *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_off_ty Number of matches removed (0 if none), or negative on error.
 * @post On success returns the number of matches removed (0 if none) and
 *       *sz holds the final length; *s may have been reallocated and *cap
 *       updated. On error returns a negative code; *s, *sz and *cap may already
 *       reflect reallocation and partial in-place edits; there is no
 *       rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_search_len (or jstr_re_rmn_from_exec when
 *   n == 1) and removes matches with the in-place iterator
 *   (jstr_internal_inplace_init/stage/commit_manual/finalize), performing
 *   in-place jstr_strmove_len/jstr_mempmove shifts and updating *sz and
 *   *cap; jstr_reserve may reallocate *s. Under JSTR_PANIC an error is
 *   printed to stderr via jstr_re_err and the process exits; errno may be
 *   set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC_VOID
jstr_re_off_ty
jstr_re_rmall_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rmn_from_exec(preg, s, sz, cap, 0, eflags, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rmall_from_exec
 *
 * Remove all regex matches starting at `start_idx`. Equivalent to
 * jstr_re_rmn_from_exec with n = SIZE_MAX.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz and *cap > *sz (asserted on the delegation path);
 *      preg was compiled by a successful jstr_re_comp.
 *      start_idx <= *sz, with start_idx == *sz allowed only when *sz ==
 *      0. The removal limit is SIZE_MAX and matching starts at
 *      start_idx, so anchored patterns are unsupported. *s may be
 *      reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_off_ty Number of matches removed (0 if none), or negative on error.
 * @post On success returns the number of matches removed (0 if none) and
 *       *sz holds the final length; *s may have been reallocated and *cap
 *       updated. On error returns a negative code; *s, *sz and *cap may already
 *       reflect reallocation and partial in-place edits; there is no
 *       rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_search_len (or jstr_re_rmn_from_exec when
 *   n == 1) and removes matches with the in-place iterator
 *   (jstr_internal_inplace_init/stage/commit_manual/finalize), performing
 *   in-place jstr_strmove_len/jstr_mempmove shifts and updating *sz and
 *   *cap; jstr_reserve may reallocate *s. Under JSTR_PANIC an error is
 *   printed to stderr via jstr_re_err and the process exits; errno may be
 *   set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC_VOID
jstr_re_off_ty
jstr_re_rmall_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rmn_from_exec(preg, s, sz, cap, start_idx, eflags, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplc_len_from_exec
 *
 * Replace the first regex match starting at `start_idx` with `rplc` of length
 * `rplc_len`, updating `*s`/`*sz`/`*cap`. Returns 1 if replaced, 0 if no
 * match, negative on error. Do not use anchored patterns.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      start_idx <= *sz, with start_idx == *sz allowed only when *sz == 0;
 *      do not use anchored patterns (^/$) because matching starts at
 *      start_idx. *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param rplc const char *R rplc Replacement bytes (non-NULL unless rplc_len == 0).
 * @param rplc_len size_t rplc_len Replacement length in bytes.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_off_ty 1 if replaced, 0 if no match, negative on error.
 * @post On a match returns 1 and *s, *sz and *cap describe the replaced string;
 *       on no match returns 0 with those outputs unchanged. On failure
 *       returns a negative code; *s, *sz and *cap may already reflect
 *       reallocation and partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_search_len and jstr_rplcat_len, which may
 *   reallocate *s via jstr_reserve (updating *sz and *cap), shift trailing
 *   bytes with jstr_strmove_len, and copy rplc with jstr_mempcpy.
 *   Under JSTR_PANIC an error is printed to stderr and the process exits;
 *   errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplc_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	/* Allow start_idx == 0 when *sz == 0 to handle empty string haystacks. */
	if (jstr_unlikely(start_idx > *sz || (start_idx == *sz && start_idx != 0)))
		return 0;
	JSTR_ASSERT_DEBUG(strlen(*s) == *sz, "re_rplc_len_from_exec: size does not match strlen.");
	regmatch_t rm;
	int ret = jstr_re_search_len(preg, *s + start_idx, *sz - start_idx, &rm, eflags | IS_NOTBOL(*s, start_idx, preg->cflags));
	if (jstr_likely(ret == JSTR_RE_RET_NOERROR)) {
		if (jstr_likely(jstr_rplcat_len(s, sz, cap, start_idx + (size_t)rm.rm_so, rplc, rplc_len, (size_t)(rm.rm_eo - rm.rm_so)) != NULL))
			return 1;
		ret = JSTR_RE_RET_ESPACE;
	} else if (ret == JSTR_RE_RET_NOMATCH) {
		return 0;
	}
	JSTR_RE_RETURN_ERR(ret, preg);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplc_len_exec
 *
 * Replace the first regex match in the entire string with `rplc`. Equivalent
 * to jstr_re_rplc_len_from_exec with start_idx = 0.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      Matching starts at offset 0, so anchored patterns are unsupported.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param rplc const char *R rplc Replacement bytes.
 * @param rplc_len size_t rplc_len Replacement length in bytes.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_off_ty 1 if replaced, 0 if no match, negative on error.
 * @post On a match returns 1 and *s, *sz and *cap describe the replaced string;
 *       on no match returns 0 with those outputs unchanged. On failure
 *       returns a negative code; *s, *sz and *cap may already reflect
 *       reallocation and partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_rplc_len_from_exec (which delegates to
 *   jstr_re_search_len) and jstr_rplcat_len, which may
 *   reallocate *s via jstr_reserve (updating *sz and *cap), shift trailing
 *   bytes with jstr_strmove_len, and copy rplc with jstr_mempcpy.
 *   Under JSTR_PANIC an error is printed to stderr and the process exits;
 *   errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplc_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplc_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags);
}
#	else
;
#	endif

#	define NMATCH_PARAM , size_t nmatch
#	define NMATCH_ARG   , nmatch
#	define NMATCH       nmatch

/**
 * @brief jstr_internal_re_rplcbackrefdigit
 *
 * Classify a backreference candidate at `p` (a lone backslash). A valid
 * `\0`..`\9` reference yields its digit value; a trailing lone backslash
 * yields -1, and a literal pair (non-digit or invalid/out-of-range group)
 * yields -2.
 *
 * @pre p and end are non-NULL with p <= end delimiting the replacement
 *      template; rm may be NULL to skip group range checks, otherwise
 *      it holds at least nmatch regmatch_t entries.
 * @param p const unsigned char *R p Pointer at the backslash.
 * @param end const unsigned char *R end End of the replacement template.
 * @param rm const regmatch_t *R rm Match groups, or NULL to skip range checks.
 * @param nmatch size_t nmatch Number of available match groups.
 *
 * @return int Digit value (>= 0), -1 trailing backslash, -2 literal pair.
 * @post Returns a digit 0..9 for a valid \0..\9 reference, -1 for a
 *       trailing lone backslash, and -2 for a literal pair or a group
 *       outside rm[0..nmatch-1]; nothing is written.
 * @par Side Effects:
 *   None; reads only the objects named in @param and writes nothing except
 *   its return value.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the objects named in @param. Callers must serialize concurrent
 *   mutation of those objects. No allocation, regex calls, or stderr
 *   output, so it introduces no async-signal-safety restriction of its own.
 *
 * @note Internal helper; `p` and `end` must be non-NULL.
 */
JSTR_FUNC
int
jstr_internal_re_rplcbackrefdigit(const unsigned char *R p, const unsigned char *R end, const regmatch_t *R rm, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	/* >=0 : valid backref digit; -1 : trailing lone backslash; -2 : literal pair */
	if (jstr_unlikely(JSTR_DIFF(end, p) < 2))
		return -1;
	int c = *(p + 1);
	if (jstr_unlikely(!jstr_isdigit(c)))
		return -2;
	c -= '0';
	if (rm != NULL) {
		if (jstr_unlikely((size_t)c >= nmatch || rm[c].rm_so < 0))
			return -2;
		JSTR_ASSERT_DEBUG((size_t)c < nmatch, "Using a backref higher than nmatch.");
	}
	return c;
}
#	else
;
#	endif

/**
 * @brief jstr_internal_re_rplcbackrefstrlen
 *
 * Compute the resulting length after expanding backreferences (`\0`..`\9`)
 * in a replacement template of length `rplc_len`. Returns `(size_t)-1` on a
 * trailing lone backslash.
 *
 * @pre rm is non-NULL with at least nmatch valid regmatch_t entries;
 *      rplc and rplc_e are non-NULL with rplc <= rplc_e delimiting the
 *      template; rplc_len is the template byte length; nmatch covers
 *      every backreference digit used.
 * @param rm const regmatch_t *R rm Match groups (non-NULL).
 * @param rplc const unsigned char *rplc Replacement template start (non-NULL).
 * @param rplc_e const unsigned char *rplc_e Replacement template end (non-NULL).
 * @param rplc_len size_t rplc_len Base replacement length.
 * @param nmatch size_t nmatch Number of match groups available.
 *
 * @return size_t Expanded length, or (size_t)-1 on error.
 * @post Returns the expanded byte length after \0..\9 expansion, or
 *       (size_t)-1 for a trailing lone backslash; no output object is
 *       modified.
 * @par Side Effects:
 *   None; scans the template with memchr and reads rm[], writing nothing
 *   except its return value.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the objects named in @param. Callers must serialize concurrent
 *   mutation of those objects. No allocation, regex calls, or stderr
 *   output, so it introduces no async-signal-safety restriction of its own.
 *
 * @note Internal helper; pointers must be non-NULL.
 */
JSTR_FUNC
size_t
jstr_internal_re_rplcbackrefstrlen(const regmatch_t *R rm, const unsigned char *rplc, const unsigned char *rplc_e, size_t rplc_len NMATCH_PARAM) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	for (; (rplc = (unsigned char *)memchr(rplc, '\\', JSTR_DIFF(rplc_e, rplc))); rplc += 2) {
		const int d = jstr_internal_re_rplcbackrefdigit(rplc, rplc_e, rm, nmatch);
		if (jstr_unlikely(d == -1))
			return (size_t)-1;
		if (d >= 0) {
			if (jstr_unlikely(rm[d].rm_eo < rm[d].rm_so))
				return (size_t)-1;
			const size_t group_len = (size_t)(rm[d].rm_eo - rm[d].rm_so);
			if (group_len >= 2) {
				const size_t add = group_len - 2;
				if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(rplc_len, add)))
					return (size_t)-1;
				rplc_len += add;
			} else {
				const size_t sub = 2 - group_len;
				if (jstr_unlikely(rplc_len < sub))
					return (size_t)-1;
				rplc_len -= sub;
			}
		}
	}
	return rplc_len;
}
#	else
;
#	endif

/**
 * @brief jstr_internal_re_rplcbackreffirst
 *
 * Return a pointer to the first backreference (`\digit`) in `backref`, or
 * NULL if none or length < 2.
 *
 * @pre backref is non-NULL and backref_len is the byte length of the
 *      template starting at backref.
 * @param backref const char *backref Replacement template (non-NULL).
 * @param backref_len size_t backref_len Template length in bytes.
 *
 * @return char * Pointer to first backref, or NULL.
 * @post Returns a pointer to the first \digit backreference in the
 *       template, or NULL when none exists or backref_len < 2; nothing
 *       is written.
 * @par Side Effects:
 *   None; reads only the objects named in @param and writes nothing except
 *   its return value.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the objects named in @param. Callers must serialize concurrent
 *   mutation of those objects. No allocation, regex calls, or stderr
 *   output, so it introduces no async-signal-safety restriction of its own.
 *
 * @note `backref` must be non-NULL.
 */
JSTR_FUNC
char *
jstr_internal_re_rplcbackreffirst(const char *backref, size_t backref_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(backref_len < 2))
		return NULL;
	const char *const end = backref + backref_len;
	while (backref + 1 < end) {
		const char *p = (const char *)memchr(backref, '\\', (size_t)(end - 1 - backref));
		if (p == NULL)
			return NULL;
		if (jstr_internal_re_rplcbackrefdigit((const unsigned char *)p, (const unsigned char *)end, NULL, 0) >= 0)
			return (char *)p;
		backref = p + 2;
	}
	return NULL;
}
#	else
;
#	endif

/**
 * @brief jstr_internal_re_rplcbackreflast
 *
 * Return a pointer just past the last backreference in `backref`, or NULL.
 *
 * @pre backref is non-NULL and backref_len is the byte length of the
 *      template starting at backref.
 * @param backref const unsigned char *backref Replacement template (non-NULL).
 * @param backref_len size_t backref_len Template length in bytes.
 *
 * @return char * Pointer past last backref, or NULL.
 * @post Returns a pointer just past the last fully contained \digit
 *       backreference, or NULL when none exists; nothing is written.
 * @par Side Effects:
 *   None; reads only the objects named in @param and writes nothing except
 *   its return value.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the objects named in @param. Callers must serialize concurrent
 *   mutation of those objects. No allocation, regex calls, or stderr
 *   output, so it introduces no async-signal-safety restriction of its own.
 *
 * @note `backref` must be non-NULL.
 */
JSTR_FUNC
char *
jstr_internal_re_rplcbackreflast(const unsigned char *backref, size_t backref_len) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *e = backref + backref_len;
	if (backref_len >= 4) {
		const unsigned char *s0 = backref + 2;
		const unsigned char *p;
		for (;;) {
			if (e <= s0)
				break;
			p = (const unsigned char *)jstr_memrchr(s0, '\\', JSTR_DIFF(e, s0));
			if (p == NULL)
				break;
			/* Only a '\digit' pair fully inside the buffer counts;
			 * never peek at *(p + 1) when p is the last byte. */
			if (jstr_internal_re_rplcbackrefdigit(p, e, NULL, 0) >= 0)
				return (char *)p + 2;
			e = p;
		}
	}
	return NULL;
}
#	else
;
#	endif

/**
 * @brief jstr_internal_re_rplcbackrefcpy
 *
 * Copy the replacement template into `mtc_dst`, expanding backreferences from
 * `rm` against source `mtc_src`. Does not NUL-terminate.
 *
 * @pre rm is non-NULL with at least nmatch valid regmatch_t entries;
 *      mtc_src is the base of the source string; mtc_dst is writable and
 *      has room for the expanded length; rplc and rplc_e delimit the
 *      template; nmatch covers every backreference digit used.
 * @param rm const regmatch_t *R rm Match groups (non-NULL).
 * @param mtc_src unsigned char *mtc_src Source string base (non-NULL).
 * @param mtc_dst unsigned char *R mtc_dst Destination buffer (non-NULL, sufficient space).
 * @param rplc const unsigned char *R rplc Replacement template start (non-NULL).
 * @param rplc_e const unsigned char *rplc_e Replacement template end (non-NULL).
 * @param nmatch size_t nmatch Number of match groups available.
 * @post mtc_dst receives the expanded replacement bytes with no NUL
 *       terminator; the function returns void and writes no other
 *       object.
 * @par Side Effects:
 *   Writes only into the caller-provided mtc_dst using jstr_mempcpy,
 *   jstr_mempmove, and memcpy; no allocation, regex calls, or I/O.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the objects named in @param. Callers must serialize concurrent
 *   mutation of those objects. No allocation, regex calls, or stderr
 *   output, so it introduces no async-signal-safety restriction of its own.
 *
 *
 * @note Internal helper; all pointers must be non-NULL.
 */
JSTR_FUNC_VOID
void
jstr_internal_re_rplcbackrefcpy(const regmatch_t *R rm, const unsigned char *mtc_src, unsigned char *R mtc_dst, const unsigned char *R rplc, const unsigned char *rplc_e NMATCH_PARAM) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	const unsigned char *rplc_o = rplc;
	for (;; rplc += 2) {
		rplc_o = rplc;
		rplc = (unsigned char *)memchr(rplc, '\\', JSTR_DIFF(rplc_e, rplc));
		if (jstr_nullchk(rplc))
			break;
		mtc_dst = (unsigned char *)jstr_mempcpy(mtc_dst, rplc_o, JSTR_DIFF(rplc, rplc_o));
		const int d = jstr_internal_re_rplcbackrefdigit(rplc, rplc_e, rm, nmatch);
		if (jstr_unlikely(d == -1)) {
			/* Trailing lone backslash: emit it literally. */
			*mtc_dst++ = '\\';
			rplc_o = rplc_e;
			break;
		}
		if (d >= 0) {
			JSTR_ASSERT_DEBUG(rm[d].rm_so >= 0 && rm[d].rm_eo >= rm[d].rm_so, "backref copy: invalid match range.");
			mtc_dst = (unsigned char *)jstr_mempmove(mtc_dst, mtc_src + rm[d].rm_so, (size_t)(rm[d].rm_eo - rm[d].rm_so));
		} else {
			*mtc_dst++ = '\\';
			*mtc_dst++ = *(rplc + 1);
		}
	}
	memcpy(mtc_dst, rplc_o, JSTR_DIFF(rplc_e, rplc_o));
}
#	else
;
#	endif

/**
 * @brief jstr_internal_re_rplcn_backref_len_from_exec
 *
 * Core implementation for replacing up to `n` matches with optional
 * backreference expansion. `backref` enables `\digit` expansion. Returns
 * number replaced, negative on error. Do not use anchored patterns.
 *
 * @pre preg, s, sz, and cap are non-NULL and *s is NUL-terminated with
 *      strlen(*s) == *sz; n == 0 returns 0 immediately; rplc_len == 0
 *      delegates to jstr_re_rmn_from_exec; start_idx <= *sz, with
 *      start_idx == *sz only when *sz == 0; nmatch is clamped to
 *      JSTR_RE_NMATCH_MAX (10); when backref is set, nmatch covers every
 *      \digit used; anchored patterns are unsupported; *s may be
 *      reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param rplc const char *R rplc Replacement template (non-NULL).
 * @param rplc_len size_t rplc_len Replacement template length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param nmatch size_t nmatch Number of match groups available.
 * @param n size_t n Maximum replacements (SIZE_MAX for all).
 * @param backref int backref Enable backreference expansion.
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of replacements (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation,
 *       the memmove to the scratch region, and partial in-place edits;
 *       there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note Internal helper; `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_internal_re_rplcn_backref_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch, size_t n, int backref) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	if (jstr_unlikely(n == 0))
		return 0;
	if (jstr_unlikely(nmatch > JSTR_RE_NMATCH_MAX))
		nmatch = JSTR_RE_NMATCH_MAX;
	if (jstr_unlikely(rplc_len == 0))
		return jstr_re_rmn_from_exec(preg, s, sz, cap, start_idx, eflags, n);
	/* Allow start_idx == 0 when *sz == 0 to handle empty string haystacks. */
	if (jstr_unlikely(start_idx > *sz || (start_idx == *sz && start_idx != 0)))
		return 0;
	/* If empty string, process at max once. */
	const unsigned char *rplc_backref1;
	const unsigned char *rplc_backref1_e;
	if (backref) {
		rplc_backref1 = (const unsigned char *)jstr_internal_re_rplcbackreffirst(rplc, rplc_len);
		if (jstr_nullchk(rplc_backref1)) {
			backref = 0;
			goto check;
		} else {
			rplc_backref1_e = (const unsigned char *)jstr_internal_re_rplcbackreflast(rplc_backref1, rplc_len - JSTR_DIFF(rplc_backref1, rplc));
			if (rplc_backref1_e == NULL)
				rplc_backref1_e = rplc_backref1 + 2;
		}
	} else {
check:
		if (n == 1 || *sz == 0)
			return jstr_re_rplc_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags);
	}
	regmatch_t rm[JSTR_RE_NMATCH_MAX];
	jstr_internal_inplace_it_ty it;
	if (jstr_unlikely(JSTR_SIZE_MUL_OVERFLOWS(*sz, 2))) {
		const int err = JSTR_RE_RET_ESPACE;
		JSTR_RE_RETURN_ERR(err, preg);
	}
	const size_t initial_cap_base = *sz * 2;
	if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(initial_cap_base, 2))) {
		const int err = JSTR_RE_RET_ESPACE;
		JSTR_RE_RETURN_ERR(err, preg);
	}
	const size_t initial_cap = initial_cap_base + 2;
	jstr_internal_inplace_init(&it, *s, sz, start_idx, n, JSTR_INPLACE_ZERO_ADVANCE);
	if (jstr_unlikely(*sz == 0))
		jstr_internal_inplace_allow_one_empty(&it);
	if (jstr_chk(jstr_reserve(s, sz, cap, initial_cap))) {
		const int err = JSTR_RE_RET_ESPACE;
		JSTR_RE_RETURN_ERR(err, preg);
	}
	JSTR_ASSERT_DEBUG(*cap >= initial_cap, "re_rplcn_backref_len_from_exec: capacity below requested scratch size.");
	memmove(*s + *sz + 1, *s, *sz);
	it.dst_base = *s + *sz + 1;
	it.dst = it.dst_base;
	it.src = *s;
	it.src_e = *s + start_idx;
	it.end = *s + *sz;
	for (;;) {
		int matched_at_end;
		size_t find_len;
		int ret = jstr_internal_re_inplace_search(preg, &it, *s, eflags, nmatch, rm, &matched_at_end, &find_len);
		if (jstr_likely(ret == JSTR_RE_RET_NOERROR)) {
			size_t emit_len;
			if (backref) {
				emit_len = jstr_internal_re_rplcbackrefstrlen(rm, rplc_backref1, rplc_backref1_e, rplc_len NMATCH_ARG);
				if (jstr_unlikely(emit_len == (size_t)-1)) {
					ret = JSTR_RE_RET_ESPACE;
					JSTR_RE_RETURN_ERR(ret, preg);
				}
			} else {
				emit_len = rplc_len;
			}
			const size_t dst_off = JSTR_DIFF(it.dst, *s);
			const size_t tail_len = JSTR_DIFF(it.end, it.src);
			if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(dst_off, tail_len) || JSTR_SIZE_ADD_OVERFLOWS(dst_off + tail_len, 2))) {
				ret = JSTR_RE_RET_ESPACE;
				JSTR_RE_RETURN_ERR(ret, preg);
			}
			size_t need = dst_off + tail_len + 2;
			if (emit_len > find_len) {
				const size_t extra = emit_len - find_len;
				if (jstr_unlikely(JSTR_SIZE_ADD_OVERFLOWS(need, extra))) {
					ret = JSTR_RE_RET_ESPACE;
					JSTR_RE_RETURN_ERR(ret, preg);
				}
				need += extra;
			}
			if (jstr_unlikely(*cap < need)) {
				if (jstr_internal_inplace_grow_begin(&it, s, sz, cap, need)) {
					ret = JSTR_RE_RET_ESPACE;
					JSTR_RE_RETURN_ERR(ret, preg);
				}
			}
			jstr_internal_inplace_stage(&it, it.src_e + rm[0].rm_so, find_len);
			const size_t prefix = it.prefix_len;
			if (backref)
				jstr_internal_re_rplcbackrefcpy(rm, (unsigned char *)it.src_e, (unsigned char *)(it.dst + prefix), (unsigned char *)rplc, (unsigned char *)rplc + rplc_len NMATCH_ARG);
			else if (rplc_len) {
				char *emitted = (char *)jstr_mempcpy(it.dst + prefix, rplc, rplc_len);
				(void)emitted;
			}
			jstr_internal_inplace_commit_manual(&it, emit_len);
			jstr_internal_inplace_consumed(&it, 1);
			if (matched_at_end || !jstr_internal_inplace_has_budget(&it))
				break;
		} else if (ret == JSTR_RE_RET_NOMATCH) {
			break;
		} else {
			JSTR_RE_RETURN_ERR(ret, preg);
		}
	}
	*sz = jstr_internal_inplace_finish_rebuild(&it, it.dst_base);
	jstr_strmove_len(*s, it.dst_base, *sz);
	return (jstr_re_off_ty)it.changed;
}
#	else
;
#	endif

#	undef NMATCH
#	undef NMATCH_ARG
#	undef NMATCH_PARAM

/**
 * @brief jstr_re_rplcn_len_from_exec
 *
 * Replace up to `n` regex matches starting at `start_idx` with `rplc`
 * (literal, no backreferences). Returns number replaced, negative on error.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      n == 0 returns 0 and rplc_len == 0 delegates to removal.
 *      start_idx <= *sz, with start_idx == *sz allowed only when *sz == 0;
 *      do not use anchored patterns (^/$) because matching starts at
 *      start_idx.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param rplc const char *R rplc Replacement bytes.
 * @param rplc_len size_t rplc_len Replacement length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param n size_t n Maximum replacements.
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of matches replaced (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation and
 *       partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplcn_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_internal_re_rplcn_backref_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, 1, n, 0);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplcn_len_exec
 *
 * Replace up to `n` regex matches in the entire string with `rplc`
 * (literal). Equivalent to jstr_re_rplcn_len_from_exec with start_idx = 0.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      n == 0 returns 0 and rplc_len == 0 delegates to removal;
 *      matching starts at offset 0, so anchored patterns are unsupported.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param rplc const char *R rplc Replacement bytes.
 * @param rplc_len size_t rplc_len Replacement length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param n size_t n Maximum replacements.
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of matches replaced (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation and
 *       partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplcn_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, n);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplcall_len_from_exec
 *
 * Replace all regex matches starting at `start_idx` with `rplc` (literal).
 * Equivalent to jstr_re_rplcn_len_from_exec with n = SIZE_MAX.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      The replacement limit is SIZE_MAX.
 *      start_idx <= *sz, with start_idx == *sz allowed only when *sz == 0;
 *      do not use anchored patterns (^/$) because matching starts at
 *      start_idx.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param rplc const char *R rplc Replacement bytes.
 * @param rplc_len size_t rplc_len Replacement length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of matches replaced (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation and
 *       partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplcall_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplcall_len_exec
 *
 * Replace all regex matches in the entire string with `rplc` (literal).
 * Equivalent to jstr_re_rplcn_len_exec with n = SIZE_MAX.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      The replacement limit is SIZE_MAX and matching starts at offset
 *      0, so anchored patterns are unsupported. *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param rplc const char *R rplc Replacement bytes.
 * @param rplc_len size_t rplc_len Replacement length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of matches replaced (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation and
 *       partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplcall_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplcn_backref_len_from_exec
 *
 * Replace up to `n` regex matches starting at `start_idx` with `rplc`,
 * expanding backreferences (`\digit`) using `nmatch` groups. Returns number
 * replaced, negative on error.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      n == 0 returns 0 and rplc_len == 0 delegates to removal.
 *      start_idx <= *sz, with start_idx == *sz allowed only when *sz == 0;
 *      do not use anchored patterns (^/$) because matching starts at
 *      start_idx.
 *      nmatch is clamped to JSTR_RE_NMATCH_MAX (10) and must cover every
 *      \digit used in rplc.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param rplc const char *R rplc Replacement template.
 * @param rplc_len size_t rplc_len Replacement template length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param nmatch size_t nmatch Number of match groups available.
 *
 * @note nmatch is clamped to JSTR_RE_NMATCH_MAX (10).
 * @param n size_t n Maximum replacements.
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of matches replaced (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation and
 *       partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplcn_backref_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_internal_re_rplcn_backref_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, nmatch, n, 1);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplcall_backref_len_exec
 *
 * Replace all regex matches in the entire string with `rplc`, expanding
 * backreferences. Equivalent to jstr_re_rplcn_backref_len_exec with n = SIZE_MAX.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      The replacement limit is SIZE_MAX and matching starts at offset
 *      0, so anchored patterns are unsupported. nmatch is clamped to
 *      JSTR_RE_NMATCH_MAX (10) and must cover every
 *      \digit used in rplc. *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param rplc const char *R rplc Replacement template.
 * @param rplc_len size_t rplc_len Replacement template length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param nmatch size_t nmatch Number of match groups available.
 *
 * @note nmatch is clamped to JSTR_RE_NMATCH_MAX (10).
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of matches replaced (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation and
 *       partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplcall_backref_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, nmatch, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplcall_backref_len_from_exec
 *
 * Replace all regex matches starting at `start_idx` with `rplc`, expanding
 * backreferences. Equivalent to jstr_re_rplcn_backref_len_from_exec with
 * n = SIZE_MAX.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      The replacement limit is SIZE_MAX. start_idx <= *sz, with
 *      start_idx == *sz allowed only when *sz == 0;
 *      do not use anchored patterns (^/$) because matching starts at
 *      start_idx.
 *      nmatch is clamped to JSTR_RE_NMATCH_MAX (10) and must cover every
 *      \digit used in rplc.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param rplc const char *R rplc Replacement template.
 * @param rplc_len size_t rplc_len Replacement template length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param nmatch size_t nmatch Number of match groups available.
 *
 * @note nmatch is clamped to JSTR_RE_NMATCH_MAX (10).
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of matches replaced (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation and
 *       partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplcall_backref_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, nmatch, (size_t)-1);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplcn_backref_len_exec
 *
 * Replace up to `n` regex matches in the entire string with `rplc`, expanding
 * backreferences.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      n == 0 returns 0 and rplc_len == 0 delegates to removal;
 *      matching starts at offset 0, so anchored patterns are unsupported.
 *      nmatch is clamped to JSTR_RE_NMATCH_MAX (10) and must cover every
 *      \digit used in rplc.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param rplc const char *R rplc Replacement template.
 * @param rplc_len size_t rplc_len Replacement template length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param nmatch size_t nmatch Number of match groups available.
 *
 * @note nmatch is clamped to JSTR_RE_NMATCH_MAX (10).
 * @param n size_t n Maximum replacements.
 *
 * @return jstr_re_off_ty Number of matches replaced (0 if none), or negative on error.
 * @post On success returns the number of matches replaced (0 if none) and
 *       *s, *sz and *cap describe the final buffer. On failure returns a
 *       negative code; *s, *sz and *cap may already reflect reallocation and
 *       partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplcn_backref_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch, size_t n) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, nmatch, n);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplc_backref_len_from_exec
 *
 * Replace the first regex match starting at `start_idx` with `rplc`,
 * expanding backreferences. Equivalent to jstr_re_rplcn_backref_len_from_exec
 * with n = 1.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      n is implicitly 1.
 *      start_idx <= *sz, with start_idx == *sz allowed only when *sz == 0;
 *      do not use anchored patterns (^/$) because matching starts at
 *      start_idx.
 *      nmatch is clamped to JSTR_RE_NMATCH_MAX (10) and must cover every
 *      \digit used in rplc.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param start_idx size_t start_idx Starting byte offset.
 * @param rplc const char *R rplc Replacement template.
 * @param rplc_len size_t rplc_len Replacement template length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param nmatch size_t nmatch Number of match groups available.
 *
 * @note nmatch is clamped to JSTR_RE_NMATCH_MAX (10).
 *
 * @return jstr_re_off_ty Number replaced (0 or 1), negative on error.
 * @post On a match returns 1 and *s, *sz and *cap describe the replaced string;
 *       on no match returns 0 with those outputs unchanged. On failure
 *       returns a negative code; *s, *sz and *cap may already reflect
 *       reallocation and partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplc_backref_len_from_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, size_t start_idx, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, start_idx, rplc, rplc_len, eflags, nmatch, 1);
}
#	else
;
#	endif

/**
 * @brief jstr_re_rplc_backref_len_exec
 *
 * Replace the first regex match in the entire string with `rplc`, expanding
 * backreferences. Equivalent to jstr_re_rplc_backref_len_from_exec with
 * start_idx = 0.
 *
 * @pre preg, s, sz, and cap are non-NULL; *s is NUL-terminated with
 *      strlen(*s) == *sz; rplc is non-NULL (also when rplc_len == 0);
 *      preg was compiled by a successful jstr_re_comp.
 *      n is implicitly 1 and matching starts at offset 0, so anchored
 *      patterns are unsupported. nmatch is clamped to JSTR_RE_NMATCH_MAX
 *      (10) and must cover every
 *      \digit used in rplc.
 *      *s may be reallocated.
 * @param preg const jstr_re_ty *R preg Compiled regex (non-NULL).
 * @param s char *R *R s Pointer to string buffer pointer (non-NULL; may be reallocated).
 * @param sz size_t *R sz Pointer to current length (non-NULL).
 * @param cap size_t *R cap Pointer to capacity (non-NULL).
 * @param rplc const char *R rplc Replacement template.
 * @param rplc_len size_t rplc_len Replacement template length.
 * @param eflags int eflags Execution flags (JSTR_RE_EF_*).
 * @param nmatch size_t nmatch Number of match groups available.
 *
 * @note nmatch is clamped to JSTR_RE_NMATCH_MAX (10).
 *
 * @return jstr_re_off_ty Number replaced (0 or 1), negative on error.
 * @post On a match returns 1 and *s, *sz and *cap describe the replaced string;
 *       on no match returns 0 with those outputs unchanged. On failure
 *       returns a negative code; *s, *sz and *cap may already reflect
 *       reallocation and partial in-place edits; there is no rollback.
 * @par Side Effects:
 *   Calls regexec through jstr_re_exec_len, may delegate to
 *   jstr_re_rmn_from_exec or jstr_re_rplc_len_from_exec, calls jstr_reserve
 *   to grow a scratch region, memmove the source past *sz, stage and commit
 *   each edit with the in-place iterator, expand backreferences with
 *   jstr_internal_re_rplcbackrefcpy when enabled, and finish with
 *   jstr_mempmove/jstr_strmove_len. Under JSTR_PANIC an error is printed to
 *   stderr and the process exits; errno may be set by malloc/regexec.
 * @par Threading and Reentrancy:
 *   No internal locks or static mutable state; reentrant when the caller
 *   owns the regex object and buffer named in @param. Callers must
 *   serialize concurrent access to a shared preg or buffer, since regexec
 *   on the same regex_t is not safe in all libc implementations.
 *   Reallocation invalidates other aliases of *s.
 *   Not async-signal-safe (malloc/regexec); the JSTR_PANIC error path
 *   exits the process.
 *
 * @note `preg`, `s`, `sz`, `cap` must be non-NULL.
 */
JSTR_FUNC
jstr_re_off_ty
jstr_re_rplc_backref_len_exec(const jstr_re_ty *R preg, char *R *R s, size_t *R sz, size_t *R cap, const char *R rplc, size_t rplc_len, int eflags, size_t nmatch) JSTR_NOEXCEPT
#	ifdef JSTR_IMPLEMENTATION
{
	return jstr_re_rplcn_backref_len_from_exec(preg, s, sz, cap, 0, rplc, rplc_len, eflags, nmatch, 1);
}
#	else
;
#	endif

JSTR_INTERNAL_END_DECLS

#	undef R
#	undef IS_NOTBOL

#endif /* JSTR_REGEX_H */
