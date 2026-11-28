
#ifndef JSTR_INTERNAL_MUSL_CTYPE_H
#	define JSTR_INTERNAL_MUSL_CTYPE_H 1

#	include "../../macros.h"

JSTR_INTERNAL_BEGIN_DECLS

#	define ISALPHA(c)  (((unsigned)c | 32) - 'a' < 26)
#	define ISDIGIT(c)  ((unsigned)c - '0' < 10)
#	define ISGRAPH(c)  ((unsigned)c - 0x21 < 0x5e)
#	define ISASCII(c)  (!(c & ~0x7f))
#	define ISBLANK(c)  ((c == ' ') | (c == '\t'))
#	define ISCNTRL(c)  ((unsigned)c < 0x20 || c == 0x7f)
#	define ISLOWER(c)  ((unsigned)c - 'a' < 26)
#	define ISUPPER(c)  ((unsigned)c - 'A' < 26)
#	define ISPRINT(c)  ((unsigned)c - 0x20 < 0x5f)
#	define ISALNUM(c)  (ISALPHA(c) | ISDIGIT(c))
#	define ISPUNCT(c)  (ISGRAPH(c) ^ ISALNUM(c))
#	define ISSPACE(c)  ((c == ' ') | ((unsigned)c - '\t' < 5))
#	define TOLOWER(c)  (c | (ISUPPER(c) ? 32 : 0))
#	define TOUPPER(c)  (c & (ISLOWER(c) ? 0x5f : (int)-1))
#	define ISXDIGIT(c) (ISDIGIT(c) | (((unsigned)c | 32) - 'a' < 6))

/**
 * @brief Test whether @p c is an alphabetic character.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is an alphabetic character, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isalpha: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression (((unsigned)c | 32) - 'a' < 26). The helper is pure: it reads
 *   no locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero when the byte is A-Z or a-z; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isalpha
 * @note Only ASCII letters are recognized; locale-specific alphabetic
 *   characters are not considered.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isalpha(int c)
JSTR_NOEXCEPT
{
	return ISALPHA((unsigned char)c);
}

/**
 * @brief Test whether @p c is a decimal digit.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a decimal digit, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isdigit: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ((unsigned)c - '0' < 10). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for bytes '0' through '9'; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isdigit
 * @note The test is ASCII-only and does not consult the current locale.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isdigit(int c)
JSTR_NOEXCEPT
{
	return ISDIGIT((unsigned char)c);
}

/**
 * @brief Test whether @p c is alphanumeric.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is an alphanumeric character, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isalnum: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ISALPHA(c) | ISDIGIT(c). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for an ASCII letter or digit; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isalnum
 * @note Combines the vendored alpha and digit tests; no locale state is read.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isalnum(int c)
JSTR_NOEXCEPT
{
	return ISALNUM((unsigned char)c);
}

/**
 * @brief Test whether @p c is an ASCII character.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is an ASCII character, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isascii: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression (!(c & ~0x7f)). The helper is pure: it reads no locale or
 *   global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero when the byte is in the range 0 through 127; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isascii
 * @note Bytes above 0x7f are rejected even when the platform char type is
 *   signed.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isascii(int c)
JSTR_NOEXCEPT
{
	return ISASCII((unsigned char)c);
}

/**
 * @brief Test whether @p c is a blank (space or tab).
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a blank (space or tab), 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isblank: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ((c == ' ') | (c == '\t')). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero only for space or horizontal tab; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isblank
 * @note Newline and the other whitespace control bytes are not blanks here.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isblank(int c)
JSTR_NOEXCEPT
{
	return ISBLANK((unsigned char)c);
}

/**
 * @brief Test whether @p c is a control character.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a control character, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_iscntrl: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ((unsigned)c < 0x20 || c == 0x7f). The helper is pure: it
 *   reads no locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for ASCII bytes 0x00-0x1f and 0x7f; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_iscntrl
 * @note The DEL byte 0x7f is classified as a control character.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_iscntrl(int c)
JSTR_NOEXCEPT
{
	return ISCNTRL((unsigned char)c);
}

/**
 * @brief Test whether @p c is a graphic character.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a graphic character, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isgraph: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ((unsigned)c - 0x21 < 0x5e). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for printable ASCII bytes except space; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isgraph
 * @note Space is deliberately excluded; use jstr_isprint to include it.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isgraph(int c)
JSTR_NOEXCEPT
{
	return ISGRAPH((unsigned char)c);
}

/**
 * @brief Test whether @p c is a lowercase letter.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a lowercase letter, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_islower: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ((unsigned)c - 'a' < 26). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for bytes 'a' through 'z'; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_islower
 * @note The test is ASCII-only, so uppercase letters return zero.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_islower(int c)
JSTR_NOEXCEPT
{
	return ISLOWER((unsigned char)c);
}

/**
 * @brief Test whether @p c is an uppercase letter.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is an uppercase letter, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isupper: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ((unsigned)c - 'A' < 26). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for bytes 'A' through 'Z'; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isupper
 * @note The test is ASCII-only, so lowercase letters return zero.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isupper(int c)
JSTR_NOEXCEPT
{
	return ISUPPER((unsigned char)c);
}

/**
 * @brief Test whether @p c is printable.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a printable character, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isprint: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ((unsigned)c - 0x20 < 0x5f). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for printable ASCII bytes including space; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isprint
 * @note Space is included here but excluded by jstr_isgraph.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isprint(int c)
JSTR_NOEXCEPT
{
	return ISPRINT((unsigned char)c);
}

/**
 * @brief Test whether @p c is punctuation.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a punctuation character, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_ispunct: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression (ISGRAPH(c) ^ ISALNUM(c)). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for printable ASCII bytes that are neither letters nor
 *   digits; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_ispunct
 * @note The result is the XOR of the vendored graph and alnum tests.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_ispunct(int c)
JSTR_NOEXCEPT
{
	return ISPUNCT((unsigned char)c);
}

/**
 * @brief Test whether @p c is whitespace.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a whitespace character, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isspace: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression ((c == ' ') | ((unsigned)c - '\t' < 5)). The helper is pure:
 *   it reads no locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for ASCII space and bytes 0x09 through 0x0d; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isspace
 * @note The set is exactly space plus the five ASCII whitespace control
 *   bytes.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isspace(int c)
JSTR_NOEXCEPT
{
	return ISSPACE((unsigned char)c);
}

/**
 * @brief Test whether @p c is a hexadecimal digit.
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Non-zero if @p c is a hexadecimal digit, 0 otherwise.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_isxdigit: apply the vendored ASCII classification test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression (ISDIGIT(c) | (((unsigned)c | 32) - 'a' < 6)). The helper is
 *   pure: it reads no locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return Non-zero for ASCII 0-9, a-f and A-F; otherwise 0.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_isxdigit
 * @note Both hex letter cases are accepted through the case-folding OR.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_isxdigit(int c)
JSTR_NOEXCEPT
{
	return ISXDIGIT((unsigned char)c);
}

/**
 * @brief Convert @p c to lowercase (ASCII).
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Lowercase form of @p c.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_tolower: apply the vendored ASCII conversion test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression (c | (ISUPPER(c) ? 32 : 0)). The helper is pure: it reads no
 *   locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return The lowercase ASCII letter, or the input byte unchanged.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_tolower
 * @note Only ASCII uppercase letters are folded; all other byte values pass
 *   through.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_tolower(int c)
JSTR_NOEXCEPT
{
	return TOLOWER((unsigned char)c);
}

/**
 * @brief Convert @p c to uppercase (ASCII).
 *
 * @internal Internal helper; not part of the public jstr API.
 *
 * @param c Input parameter.
 * @return Uppercase form of @p c.
 *
 * @note Pointer parameters must be non-NULL unless the length is 0; empty inputs and boundary lengths are handled by the implementation. This helper is internal and may change without notice.
 */
/**
 * @brief jstr_toupper: apply the vendored ASCII conversion test.
 *
 * @details Casts @p c to unsigned char and evaluates the vendored musl ASCII
 *   expression (c & (ISLOWER(c) ? 0x5f : (int)-1)). The helper is pure: it
 *   reads no locale or global state and writes no caller object.
 *
 * @pre No precondition beyond supplying an int value; all bit patterns of @p
 *   c are accepted.
 * @param c Byte value to classify or convert.
 * @return The uppercase ASCII letter, or the input byte unchanged.
 * @post No caller-owned object and no global state is modified.
 * @par Side Effects:
 *   None; only the scalar input and a compile-time ASCII expression are used.
 * @par Threading and Reentrancy:
 *   Safe for concurrent use; the helper has no mutable state, allocation, or
 *   I/O and is reentrant.
 * @anchor spec_jstr_toupper
 * @note Only ASCII lowercase letters are folded; all other byte values pass
 *   through.
 */
JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int
jstr_toupper(int c)
JSTR_NOEXCEPT
{
	return TOUPPER((unsigned char)c);
}

#	undef ISALPHA
#	undef ISDIGIT
#	undef ISGRAPH
#	undef ISASCII
#	undef ISBLANK
#	undef ISCNTRL
#	undef ISLOWER
#	undef ISUPPER
#	undef ISPRINT
#	undef ISALNUM
#	undef ISPUNCT
#	undef ISSPACE
#	undef TOLOWER
#	undef TOUPPER
#	undef ISXDIGIT

JSTR_INTERNAL_END_DECLS

#endif /* JSTR_INTERNAL_MUSL_CTYPE_H */
