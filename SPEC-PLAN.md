# SPEC-PLAN — jstring

## Scope

Planning only. No source comments or tests modified before all five project plans were complete.

## 1. Inventory

| # | Function | File:Line | Params | Return |
|---:|---|---|---|---|
| 1 | `jstr_empty` | `include/builder.h:94` | `char *R s, size_t *R sz` | `JSTR_FUNC_VOID
static JSTR_ATTR_INLINE void` |
| 2 | `jstr_io_print` | `include/builder.h:369` | `const jstr_ty *j` | `JSTR_FUNC
static JSTR_ATTR_INLINE
jstr_ret_ty` |
| 3 | `JSTR_ATTR_ACCESS` | `include/builder.h:451` | `(__read_only__, 4, 5)) JSTR_NONNULL((1)) JSTR_NONNULL((2)) JSTR_NONNULL((3)) static JSTR_ATTR_INLINE jstr_ret_ty jstr_cat(char *R *R s, size_t *R sz, size_t *R cap, const jstr_cat_arg_ty *args, size_t nargs` | `JSTR_FUNC_MAY_NULL` |
| 4 | `JSTR_NONNULL` | `include/builder.h:488` | `(1)) static JSTR_ATTR_INLINE jstr_ret_ty jstr_cat_j(jstr_ty *j, const jstr_cat_arg_ty *args, size_t nargs` | `JSTR_FUNC_MAY_NULL` |
| 5 | `jstr_append_unsafe` | `include/builder.h:534` | `char *R s, size_t sz, const char *R src` | `JSTR_FUNC_VOID
static JSTR_ATTR_INLINE void` |
| 6 | `jstr_strset` | `include/builder.h:603` | `char *s, int c` | `JSTR_FUNC_VOID
static JSTR_ATTR_INLINE void` |
| 7 | `jstr_pushbackn_len_unsafe_p` | `include/builder.h:683` | `char *s, size_t sz, int c, size_t n` | `JSTR_FUNC
static JSTR_ATTR_INLINE char *` |
| 8 | `jstr_internal_inplace_init` | `include/internal/inplace.h:63` | `jstr_internal_inplace_it_ty *it, char *base, size_t *sz, size_t *cap, size_t start_idx, size_t n, jstr_internal_inplace_zero_ty zero` | `static JSTR_ATTR_INLINE void` |
| 9 | `jstr_internal_inplace_rebase` | `include/internal/inplace.h:110` | `jstr_internal_inplace_it_ty *it, uintptr_t old_base` | `static JSTR_ATTR_INLINE void` |
| 10 | `jstr_internal_inplace_stage` | `include/internal/inplace.h:148` | `jstr_internal_inplace_it_ty *it, const char *match, size_t find_len` | `static JSTR_ATTR_INLINE void` |
| 11 | `jstr_internal_inplace_commit` | `include/internal/inplace.h:189` | `jstr_internal_inplace_it_ty *it, const char *rplc, size_t rplc_len` | `static JSTR_ATTR_INLINE void` |
| 12 | `jstr_internal_inplace_commit_manual` | `include/internal/inplace.h:239` | `jstr_internal_inplace_it_ty *it, size_t emit_len` | `static JSTR_ATTR_INLINE void` |
| 13 | `jstr_internal_inplace_commit_ov` | `include/internal/inplace.h:288` | `jstr_internal_inplace_it_ty *it, const char *rplc, size_t rplc_len` | `static JSTR_ATTR_INLINE void` |
| 14 | `jstr_internal_inplace_finalize` | `include/internal/inplace.h:324` | `jstr_internal_inplace_it_ty *it` | `static JSTR_ATTR_INLINE size_t` |
| 15 | `jstr_isalpha` | `include/internal/musl/ctype.h:35` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 16 | `jstr_isdigit` | `include/internal/musl/ctype.h:54` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 17 | `jstr_isalnum` | `include/internal/musl/ctype.h:73` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 18 | `jstr_isascii` | `include/internal/musl/ctype.h:92` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 19 | `jstr_isblank` | `include/internal/musl/ctype.h:111` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 20 | `jstr_iscntrl` | `include/internal/musl/ctype.h:130` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 21 | `jstr_isgraph` | `include/internal/musl/ctype.h:149` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 22 | `jstr_islower` | `include/internal/musl/ctype.h:168` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 23 | `jstr_isupper` | `include/internal/musl/ctype.h:187` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 24 | `jstr_isprint` | `include/internal/musl/ctype.h:206` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 25 | `jstr_ispunct` | `include/internal/musl/ctype.h:225` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 26 | `jstr_isspace` | `include/internal/musl/ctype.h:244` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 27 | `jstr_isxdigit` | `include/internal/musl/ctype.h:263` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 28 | `jstr_tolower` | `include/internal/musl/ctype.h:282` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 29 | `jstr_toupper` | `include/internal/musl/ctype.h:301` | `int c` | `JSTR_ATTR_INLINE
JSTR_ATTR_CONST
static int` |
| 30 | `jstr_internal_memrchr_musl` | `include/internal/musl/stdstring.h:44` | `const void *s, int c, size_t n` | `JSTR_FUNC_PURE
static void *` |
| 31 | `jstr_internal_strcasechrnul_musl` | `include/internal/musl/stdstring.h:83` | `const char *s, int c` | `JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC_PURE
static char *` |
| 32 | `jstr_internal_memcasechr_musl` | `include/internal/musl/stdstring.h:119` | `const void *s, int c, size_t n` | `JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC_PURE
static void *` |
| 33 | `jstr_internal_strnchr_musl` | `include/internal/musl/stdstring.h:160` | `const char *s, int c, size_t n` | `JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC_PURE
static char *` |
| 34 | `jstr_internal_strncasechr_musl` | `include/internal/musl/stdstring.h:198` | `const char *s, int c, size_t n` | `JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC_PURE
static char *` |
| 35 | `jstr_internal_memspn_musl` | `include/internal/musl/stdstring.h:242` | `const void *s, const char *c, size_t n` | `JSTR_FUNC_PURE
static size_t` |
| 36 | `jstr_internal_memcspn_musl` | `include/internal/musl/stdstring.h:274` | `const void *s, const char *c, size_t n` | `JSTR_FUNC_PURE
static size_t` |
| 37 | `jstr_internal_memrspn_musl` | `include/internal/musl/stdstring.h:306` | `const void *s, const char *c, size_t n` | `JSTR_FUNC_PURE
static size_t` |
| 38 | `jstr_internal_memrcspn_musl` | `include/internal/musl/stdstring.h:338` | `const void *s, const char *c, size_t n` | `JSTR_FUNC_PURE
static size_t` |
| 39 | `JSTR_CONCAT` | `include/internal/musl/strstr-lt8.h:38` | `JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, size_t hs_len, const unsigned char *ne, unsigned int ne_len` | `JSTR_FUNC_PURE
static char *` |
| 40 | `JSTR_CONCAT` | `include/internal/musl/strstr-lt8.h:63` | `JSTR_INTERNAL_STRSTR234_FUNC_NAME, 2)(const unsigned char *h, size_t k, const unsigned char *n` | `JSTR_FUNC_PURE
static char *` |
| 41 | `JSTR_CONCAT` | `include/internal/musl/strstr-lt8.h:93` | `JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, size_t hs_len, const unsigned char *ne, unsigned int ne_len` | `JSTR_FUNC_PURE
static char *` |
| 42 | `JSTR_CONCAT` | `include/internal/musl/strstr-lt8.h:121` | `JSTR_INTERNAL_STRSTR234_FUNC_NAME, _8more)(const unsigned char *hs, unsigned int hs_len, const unsigned char *ne, size_t ne_len` | `JSTR_FUNC_PURE
static void *` |
| 43 | `JSTR_CONCAT` | `include/internal/musl/strstr-lt8.h:157` | `JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, const unsigned char *ne, unsigned int ne_len` | `JSTR_FUNC_PURE
static char *` |
| 44 | `JSTR_CONCAT` | `include/internal/musl/strstr-lt8.h:184` | `JSTR_INTERNAL_STRSTR234_FUNC_NAME, 2)(const unsigned char *h, const unsigned char *n` | `JSTR_FUNC_PURE
static char *` |
| 45 | `JSTR_CONCAT` | `include/internal/musl/twoway.h:55` | `JSTR_INTERNAL_MUSL_FUNC_NAME, _comp)(jstr_internal_twoway_ty *t, const unsigned char *ne #ifndef JSTR_INTERNAL_MUSL_CHECK_EOL                                          ,                                          size_t needle_len #endif` | `JSTR_FUNC_VOID
JSTR_ATTR_INLINE
static void` |
| 46 | `JSTR_CONCAT` | `include/internal/musl/twoway.h:147` | `JSTR_INTERNAL_MUSL_FUNC_NAME, _exec)(const jstr_internal_twoway_ty *t, const unsigned char *hs #ifndef JSTR_INTERNAL_MUSL_CHECK_EOL                                          ,                                          const size_t hs_len #endif                                          ,                                          const unsigned char *ne #ifndef JSTR_INTERNAL_MUSL_CHECK_EOL                                          ,                                          const size_t needle_len #endif` | `JSTR_FUNC_PURE
JSTR_ATTR_INLINE
static char *` |
| 47 | `JSTR_INTERNAL_MUSL_FUNC_NAME` | `include/internal/musl/twoway.h:235` | `const unsigned char *haystack #ifndef JSTR_INTERNAL_MUSL_CHECK_EOL                      ,                      const size_t haystack_len #endif                      ,                      const unsigned char *needle #ifndef JSTR_INTERNAL_MUSL_CHECK_EOL                      ,                      const size_t needle_len #endif` | `JSTR_FUNC_PURE
static char *` |
| 48 | `jstr_internal_simd_stpcpy` | `include/internal/simd.h:124` | `char *R dst, const char *R src` | `JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_FUNC
static char *` |
| 49 | `jstr_internal_simd_strncasechr` | `include/internal/simd.h:179` | `const char *s, int c, size_t n` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static char *` |
| 50 | `jstr_internal_simd_strnchr` | `include/internal/simd.h:238` | `const char *s, int c, size_t n` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static char *` |
| 51 | `jstr_internal_simd_strchrnul` | `include/internal/simd.h:292` | `const char *s, int c` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static char *` |
| 52 | `jstr_internal_simd_strchr` | `include/internal/simd.h:332` | `const char *s, int c` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_ATTR_INLINE
static char *` |
| 53 | `jstr_internal_simd_strcasechrnul` | `include/internal/simd.h:355` | `const char *s, int c` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static char *` |
| 54 | `jstr_internal_simd_strcasechr` | `include/internal/simd.h:398` | `const char *s, int c` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
JSTR_ATTR_INLINE
static char *` |
| 55 | `jstr_internal_simd_memcasechr` | `include/internal/simd.h:422` | `const void *s, int c, size_t n` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static void *` |
| 56 | `jstr_internal_simd_memrchr` | `include/internal/simd.h:483` | `const void *s, int c, size_t n` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static void *` |
| 57 | `jstr_internal_simd_countchr` | `include/internal/simd.h:534` | `const char *s, int c` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static size_t` |
| 58 | `jstr_internal_simd_countchr_len` | `include/internal/simd.h:577` | `const void *s, int c, size_t n` | `JSTR_FUNC_PURE
JSTR_ATTR_NO_SANITIZE_ADDRESS
JSTR_ATTR_NO_SANITIZE_THREAD
static size_t` |
| 59 | `jstr_internal_simd_tolower_vec` | `include/internal/simd.h:616` | `const VEC v` | `JSTR_ATTR_CONST
JSTR_ATTR_INLINE
static VEC` |
| 60 | `jstr_internal_simd_tolowerstr_len` | `include/internal/simd.h:639` | `char *s, size_t n` | `JSTR_FUNC_VOID
static void` |
| 61 | `jstr_internal_simd_tolowerstr_p` | `include/internal/simd.h:668` | `char *s` | `JSTR_FUNC_VOID
static char *` |
| 62 | `jstr_internal_simd_toupper_vec` | `include/internal/simd.h:698` | `const VEC v` | `JSTR_ATTR_CONST
JSTR_ATTR_INLINE
static VEC` |
| 63 | `jstr_internal_simd_toupperstr_len` | `include/internal/simd.h:725` | `char *s, size_t n` | `JSTR_FUNC_VOID
static void` |
| 64 | `jstr_internal_simd_toupperstr_p` | `include/internal/simd.h:754` | `char *s` | `JSTR_FUNC_VOID
static char *` |
| 65 | `jstr_internal_simd_memmem` | `include/internal/simd.h:807` | `const void *hs, size_t hs_len, const void *ne, size_t ne_len` | `JSTR_FUNC_PURE
static void *` |
| 66 | `jstr_internal_io_ftw_map_callback` | `include/io.h:1351` | `int ret, int actionretval, int at_root, jstr_internal_io_ftw_state_ty on_continue` | `static jstr_internal_io_ftw_state_ty` |
| 67 | `jstr_internal_io_ftw_map_child` | `include/io.h:1386` | `jstr_internal_io_ftw_state_ty child` | `static jstr_internal_io_ftw_state_ty` |
| 68 | `jstr_internal_io_ftw_walk` | `include/io.h:1422` | `struct jstr_internal_io_ftw_data *a, jstr_io_path_size_ty dirpath_len, int dirfd, jstr_internal_io_ftw_state_ty *out_state` | `static int` |
| 69 | `jstr_internal_itoa_digit` | `include/itoa.h:32` | `unsigned long long d` | `JSTR_FUNC
static char` |
| 70 | `JSTR_INTERNAL_CAST` | `include/macros.h:529` | `T, Other other` | `static T` |
| 71 | `JSTR_NONNULL` | `include/macros.h:888` | `(1)) JSTR_NONNULL((3)) JSTR_ATTR_FORMAT(printf, 4, 0) JSTR_ATTR_NOINLINE JSTR_ATTR_COLD static int jstr_internal_verr(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, va_list args` | `JSTR_FUNC_VOID_MAY_NULL` |
| 72 | `JSTR_NONNULL` | `include/macros.h:908` | `(1)) JSTR_NONNULL((3)) JSTR_ATTR_FORMAT(printf, 4, 5) JSTR_ATTR_NOINLINE JSTR_ATTR_COLD static int jstr_internal_err(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, ...` | `JSTR_FUNC_VOID_MAY_NULL` |
| 73 | `JSTR_NONNULL` | `include/macros.h:924` | `(1)) JSTR_NONNULL((3)) JSTR_ATTR_FORMAT(printf, 4, 5) JSTR_ATTR_NOINLINE JSTR_ATTR_COLD static void jstr_internal_errdie(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, ...` | `JSTR_FUNC_VOID_MAY_NULL` |
| 74 | `jstr_internal_re_inplace_scan_guard` | `include/regex.h:246` | `const jstr_internal_inplace_it_ty *it, int *matched_at_end` | `static JSTR_ATTR_INLINE int` |
| 75 | `jstr_internal_re_inplace_eflags` | `include/regex.h:280` | `const jstr_internal_inplace_it_ty *it, const char *s, const jstr_re_ty *preg, int eflags` | `static JSTR_ATTR_INLINE int` |
| 76 | `jstr_re_verr` | `include/regex.h:353` | `jstr_re_ret_ty errcode, const jstr_re_ty *preg, const char *fmt, va_list args` | `JSTR_FUNC_VOID
JSTR_ATTR_COLD
JSTR_ATTR_NOINLINE
static int` |
| 77 | `jstr_mempset` | `include/stdstring.h:368` | `void *s, int c, size_t n` | `JSTR_ATTR_ACCESS((__read_write__, 1, 3))
JSTR_FUNC
static JSTR_ATTR_INLINE
void *` |
| 78 | `jstr_stpset_len` | `include/stdstring.h:385` | `char *s, int c, size_t n` | `JSTR_ATTR_ACCESS((__read_write__, 1, 3))
JSTR_FUNC
static JSTR_ATTR_INLINE
char *` |
| 79 | `jstr_stpset` | `include/stdstring.h:404` | `char *s, int c` | `JSTR_ATTR_ACCESS((__read_write__, 1, 2))
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
char *` |
| 80 | `jstr_bzero` | `include/stdstring.h:419` | `void *s, size_t n` | `JSTR_ATTR_ACCESS((__read_write__, 1, 2))
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void` |
| 81 | `jstr_strzero` | `include/stdstring.h:434` | `char *s` | `JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void` |
| 82 | `jstr_memnchr` | `include/stdstring.h:473` | `const void *s, int c, size_t sz, size_t n` | `JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
void *` |
| 83 | `jstr_strnchr_len` | `include/stdstring.h:492` | `const char *s, int c, size_t sz, size_t n` | `JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
char *` |
| 84 | `jstr_mempmove` | `include/stdstring.h:535` | `void *dst, const void *src, size_t n` | `JSTR_ATTR_ACCESS((__write_only__, 1, 3))
JSTR_FUNC
static JSTR_ATTR_INLINE
void *` |
| 85 | `jstr_strmove_len` | `include/stdstring.h:554` | `char *dst, const char *src, size_t n` | `JSTR_ATTR_ACCESS((__write_only__, 1, 3))
JSTR_FUNC_VOID
static JSTR_ATTR_INLINE
void` |
| 86 | `jstr_memchrnul` | `include/string.h:270` | `const void *s, int c, size_t sz` | `JSTR_ATTR_ACCESS((__read_only__, 1, 3))
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
void *` |
| 87 | `jstr_cmpeq` | `include/string.h:503` | `const void *s1, size_t s1_len, const void *s2, size_t s2_len` | `JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int` |
| 88 | `JSTR_ATTR_ACCESS` | `include/string.h:617` | `(__read_only__, 3, 4)) JSTR_FUNC_PURE static JSTR_ATTR_INLINE int jstr_ends_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len` | `JSTR_ATTR_ACCESS((__read_only__, 1, 2))` |
| 89 | `jstr_ends` | `include/string.h:644` | `const char *hs, const char *ne` | `JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int` |
| 90 | `JSTR_ATTR_ACCESS` | `include/string.h:764` | `(__read_only__, 3, 4)) JSTR_FUNC_PURE static JSTR_ATTR_INLINE int jstr_starts_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len` | `JSTR_ATTR_ACCESS((__read_only__, 1, 2))` |
| 91 | `jstr_starts` | `include/string.h:791` | `const char *hs, const char *ne` | `JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int` |
| 92 | `jstr_twoway_set_len` | `include/struct.h:57` | `jstr_twoway_ty *t, size_t len` | `static JSTR_ATTR_INLINE void` |
| 93 | `jstr_twoway_get_len` | `include/struct.h:64` | `const jstr_twoway_ty *t` | `static JSTR_ATTR_INLINE
size_t` |

## 2. Analysis against required tags

Jstring has Doxygen docs in many headers but current `docs/spec_check.py` only enforces 5 anchors; it must be treated carefully to avoid broad behavior changes. This initiative requires every inventoried function/thing to carry `@brief` name/purpose, description, `@pre`, `@param` per real parameter, `@return` for non-void, `@post`, `@par Side Effects:`, `@par Threading and Reentrancy:`, `@note`, and unique `@anchor spec_<name>`. Phase 2 will add missing tags in comments only, preserving existing semantics and macros.

Test gaps: rich existing tests; Phase 3 will add spec-derived positive/negative/boundary cases, especially for functions lacking direct tests, using existing test harness conventions.

## 3. Drafted Doxygen spec text

Template:

```c
/**
 * @brief <name>: <one-line purpose>
 *
 * <Behavior and assumptions.>
 *
 * @pre <caller obligations / state assumptions>.
 * @param <type> <name> <description>.
 *
 * @return <type> <meaning>.
 * @post <guarantees on success/failure; what is/isn't written>.
 * @par Side Effects:
 *   <global/IO/allocation effects, or "None">.
 * @par Threading and Reentrancy:
 *   <locks/static mutable state/reentrancy/ownership>.
 *
 * @note <caveats>.
 * @anchor spec_<name>
 */
```

### Drafted per-function notes

#### 1. `jstr_empty` — `include/builder.h:94`
- Params: `char *R s, size_t *R sz`
- Draft: add required tags/anchor `spec_jstr_empty`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 2. `jstr_io_print` — `include/builder.h:369`
- Params: `const jstr_ty *j`
- Draft: add required tags/anchor `spec_jstr_io_print`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 3. `JSTR_ATTR_ACCESS` — `include/builder.h:451`
- Params: `(__read_only__, 4, 5))
JSTR_NONNULL((1))
JSTR_NONNULL((2))
JSTR_NONNULL((3))
static JSTR_ATTR_INLINE
jstr_ret_ty
jstr_cat(char *R *R s, size_t *R sz, size_t *R cap, const jstr_cat_arg_ty *args, size_t nargs`
- Draft: add required tags/anchor `spec_JSTR_ATTR_ACCESS`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 4. `JSTR_NONNULL` — `include/builder.h:488`
- Params: `(1))
static JSTR_ATTR_INLINE
jstr_ret_ty
jstr_cat_j(jstr_ty *j, const jstr_cat_arg_ty *args, size_t nargs`
- Draft: add required tags/anchor `spec_JSTR_NONNULL`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 5. `jstr_append_unsafe` — `include/builder.h:534`
- Params: `char *R s, size_t sz, const char *R src`
- Draft: add required tags/anchor `spec_jstr_append_unsafe`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 6. `jstr_strset` — `include/builder.h:603`
- Params: `char *s, int c`
- Draft: add required tags/anchor `spec_jstr_strset`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 7. `jstr_pushbackn_len_unsafe_p` — `include/builder.h:683`
- Params: `char *s, size_t sz, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_pushbackn_len_unsafe_p`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 8. `jstr_internal_inplace_init` — `include/internal/inplace.h:63`
- Params: `jstr_internal_inplace_it_ty *it, char *base, size_t *sz, size_t *cap, size_t start_idx, size_t n, jstr_internal_inplace_zero_ty zero`
- Draft: add required tags/anchor `spec_jstr_internal_inplace_init`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 9. `jstr_internal_inplace_rebase` — `include/internal/inplace.h:110`
- Params: `jstr_internal_inplace_it_ty *it, uintptr_t old_base`
- Draft: add required tags/anchor `spec_jstr_internal_inplace_rebase`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 10. `jstr_internal_inplace_stage` — `include/internal/inplace.h:148`
- Params: `jstr_internal_inplace_it_ty *it, const char *match, size_t find_len`
- Draft: add required tags/anchor `spec_jstr_internal_inplace_stage`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 11. `jstr_internal_inplace_commit` — `include/internal/inplace.h:189`
- Params: `jstr_internal_inplace_it_ty *it, const char *rplc, size_t rplc_len`
- Draft: add required tags/anchor `spec_jstr_internal_inplace_commit`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 12. `jstr_internal_inplace_commit_manual` — `include/internal/inplace.h:239`
- Params: `jstr_internal_inplace_it_ty *it, size_t emit_len`
- Draft: add required tags/anchor `spec_jstr_internal_inplace_commit_manual`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 13. `jstr_internal_inplace_commit_ov` — `include/internal/inplace.h:288`
- Params: `jstr_internal_inplace_it_ty *it, const char *rplc, size_t rplc_len`
- Draft: add required tags/anchor `spec_jstr_internal_inplace_commit_ov`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 14. `jstr_internal_inplace_finalize` — `include/internal/inplace.h:324`
- Params: `jstr_internal_inplace_it_ty *it`
- Draft: add required tags/anchor `spec_jstr_internal_inplace_finalize`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 15. `jstr_isalpha` — `include/internal/musl/ctype.h:35`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isalpha`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 16. `jstr_isdigit` — `include/internal/musl/ctype.h:54`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isdigit`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 17. `jstr_isalnum` — `include/internal/musl/ctype.h:73`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isalnum`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 18. `jstr_isascii` — `include/internal/musl/ctype.h:92`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isascii`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 19. `jstr_isblank` — `include/internal/musl/ctype.h:111`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isblank`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 20. `jstr_iscntrl` — `include/internal/musl/ctype.h:130`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_iscntrl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 21. `jstr_isgraph` — `include/internal/musl/ctype.h:149`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isgraph`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 22. `jstr_islower` — `include/internal/musl/ctype.h:168`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_islower`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 23. `jstr_isupper` — `include/internal/musl/ctype.h:187`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isupper`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 24. `jstr_isprint` — `include/internal/musl/ctype.h:206`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isprint`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 25. `jstr_ispunct` — `include/internal/musl/ctype.h:225`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_ispunct`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 26. `jstr_isspace` — `include/internal/musl/ctype.h:244`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isspace`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 27. `jstr_isxdigit` — `include/internal/musl/ctype.h:263`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_isxdigit`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 28. `jstr_tolower` — `include/internal/musl/ctype.h:282`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_tolower`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 29. `jstr_toupper` — `include/internal/musl/ctype.h:301`
- Params: `int c`
- Draft: add required tags/anchor `spec_jstr_toupper`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 30. `jstr_internal_memrchr_musl` — `include/internal/musl/stdstring.h:44`
- Params: `const void *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_memrchr_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 31. `jstr_internal_strcasechrnul_musl` — `include/internal/musl/stdstring.h:83`
- Params: `const char *s, int c`
- Draft: add required tags/anchor `spec_jstr_internal_strcasechrnul_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 32. `jstr_internal_memcasechr_musl` — `include/internal/musl/stdstring.h:119`
- Params: `const void *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_memcasechr_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 33. `jstr_internal_strnchr_musl` — `include/internal/musl/stdstring.h:160`
- Params: `const char *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_strnchr_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 34. `jstr_internal_strncasechr_musl` — `include/internal/musl/stdstring.h:198`
- Params: `const char *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_strncasechr_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 35. `jstr_internal_memspn_musl` — `include/internal/musl/stdstring.h:242`
- Params: `const void *s, const char *c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_memspn_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 36. `jstr_internal_memcspn_musl` — `include/internal/musl/stdstring.h:274`
- Params: `const void *s, const char *c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_memcspn_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 37. `jstr_internal_memrspn_musl` — `include/internal/musl/stdstring.h:306`
- Params: `const void *s, const char *c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_memrspn_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 38. `jstr_internal_memrcspn_musl` — `include/internal/musl/stdstring.h:338`
- Params: `const void *s, const char *c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_memrcspn_musl`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 39. `JSTR_CONCAT` — `include/internal/musl/strstr-lt8.h:38`
- Params: `JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, size_t hs_len, const unsigned char *ne, unsigned int ne_len`
- Draft: add required tags/anchor `spec_JSTR_CONCAT`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 40. `JSTR_CONCAT` — `include/internal/musl/strstr-lt8.h:63`
- Params: `JSTR_INTERNAL_STRSTR234_FUNC_NAME, 2)(const unsigned char *h, size_t k, const unsigned char *n`
- Draft: add required tags/anchor `spec_JSTR_CONCAT`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 41. `JSTR_CONCAT` — `include/internal/musl/strstr-lt8.h:93`
- Params: `JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, size_t hs_len, const unsigned char *ne, unsigned int ne_len`
- Draft: add required tags/anchor `spec_JSTR_CONCAT`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 42. `JSTR_CONCAT` — `include/internal/musl/strstr-lt8.h:121`
- Params: `JSTR_INTERNAL_STRSTR234_FUNC_NAME, _8more)(const unsigned char *hs, unsigned int hs_len, const unsigned char *ne, size_t ne_len`
- Draft: add required tags/anchor `spec_JSTR_CONCAT`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 43. `JSTR_CONCAT` — `include/internal/musl/strstr-lt8.h:157`
- Params: `JSTR_INTERNAL_STRSTR234_FUNC_NAME, _lt8)(const unsigned char *hs, const unsigned char *ne, unsigned int ne_len`
- Draft: add required tags/anchor `spec_JSTR_CONCAT`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 44. `JSTR_CONCAT` — `include/internal/musl/strstr-lt8.h:184`
- Params: `JSTR_INTERNAL_STRSTR234_FUNC_NAME, 2)(const unsigned char *h, const unsigned char *n`
- Draft: add required tags/anchor `spec_JSTR_CONCAT`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 45. `JSTR_CONCAT` — `include/internal/musl/twoway.h:55`
- Params: `JSTR_INTERNAL_MUSL_FUNC_NAME, _comp)(jstr_internal_twoway_ty *t, const unsigned char *ne
#ifndef JSTR_INTERNAL_MUSL_CHECK_EOL
                                         ,
                                         size_t needle_len
#endif`
- Draft: add required tags/anchor `spec_JSTR_CONCAT`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 46. `JSTR_CONCAT` — `include/internal/musl/twoway.h:147`
- Params: `JSTR_INTERNAL_MUSL_FUNC_NAME, _exec)(const jstr_internal_twoway_ty *t, const unsigned char *hs
#ifndef JSTR_INTERNAL_MUSL_CHECK_EOL
                                         ,
                                         const size_t hs_len
#endif
                                         ,
                                         const unsigned char *ne
#ifndef JSTR_INTERNAL_MUSL_CHECK_EOL
                                         ,
                                         const size_t needle_len
#endif`
- Draft: add required tags/anchor `spec_JSTR_CONCAT`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 47. `JSTR_INTERNAL_MUSL_FUNC_NAME` — `include/internal/musl/twoway.h:235`
- Params: `const unsigned char *haystack
#ifndef JSTR_INTERNAL_MUSL_CHECK_EOL
                     ,
                     const size_t haystack_len
#endif
                     ,
                     const unsigned char *needle
#ifndef JSTR_INTERNAL_MUSL_CHECK_EOL
                     ,
                     const size_t needle_len
#endif`
- Draft: add required tags/anchor `spec_JSTR_INTERNAL_MUSL_FUNC_NAME`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 48. `jstr_internal_simd_stpcpy` — `include/internal/simd.h:124`
- Params: `char *R dst, const char *R src`
- Draft: add required tags/anchor `spec_jstr_internal_simd_stpcpy`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 49. `jstr_internal_simd_strncasechr` — `include/internal/simd.h:179`
- Params: `const char *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_simd_strncasechr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 50. `jstr_internal_simd_strnchr` — `include/internal/simd.h:238`
- Params: `const char *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_simd_strnchr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 51. `jstr_internal_simd_strchrnul` — `include/internal/simd.h:292`
- Params: `const char *s, int c`
- Draft: add required tags/anchor `spec_jstr_internal_simd_strchrnul`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 52. `jstr_internal_simd_strchr` — `include/internal/simd.h:332`
- Params: `const char *s, int c`
- Draft: add required tags/anchor `spec_jstr_internal_simd_strchr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 53. `jstr_internal_simd_strcasechrnul` — `include/internal/simd.h:355`
- Params: `const char *s, int c`
- Draft: add required tags/anchor `spec_jstr_internal_simd_strcasechrnul`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 54. `jstr_internal_simd_strcasechr` — `include/internal/simd.h:398`
- Params: `const char *s, int c`
- Draft: add required tags/anchor `spec_jstr_internal_simd_strcasechr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 55. `jstr_internal_simd_memcasechr` — `include/internal/simd.h:422`
- Params: `const void *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_simd_memcasechr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 56. `jstr_internal_simd_memrchr` — `include/internal/simd.h:483`
- Params: `const void *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_simd_memrchr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 57. `jstr_internal_simd_countchr` — `include/internal/simd.h:534`
- Params: `const char *s, int c`
- Draft: add required tags/anchor `spec_jstr_internal_simd_countchr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 58. `jstr_internal_simd_countchr_len` — `include/internal/simd.h:577`
- Params: `const void *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_simd_countchr_len`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 59. `jstr_internal_simd_tolower_vec` — `include/internal/simd.h:616`
- Params: `const VEC v`
- Draft: add required tags/anchor `spec_jstr_internal_simd_tolower_vec`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 60. `jstr_internal_simd_tolowerstr_len` — `include/internal/simd.h:639`
- Params: `char *s, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_simd_tolowerstr_len`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 61. `jstr_internal_simd_tolowerstr_p` — `include/internal/simd.h:668`
- Params: `char *s`
- Draft: add required tags/anchor `spec_jstr_internal_simd_tolowerstr_p`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 62. `jstr_internal_simd_toupper_vec` — `include/internal/simd.h:698`
- Params: `const VEC v`
- Draft: add required tags/anchor `spec_jstr_internal_simd_toupper_vec`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 63. `jstr_internal_simd_toupperstr_len` — `include/internal/simd.h:725`
- Params: `char *s, size_t n`
- Draft: add required tags/anchor `spec_jstr_internal_simd_toupperstr_len`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 64. `jstr_internal_simd_toupperstr_p` — `include/internal/simd.h:754`
- Params: `char *s`
- Draft: add required tags/anchor `spec_jstr_internal_simd_toupperstr_p`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 65. `jstr_internal_simd_memmem` — `include/internal/simd.h:807`
- Params: `const void *hs, size_t hs_len, const void *ne, size_t ne_len`
- Draft: add required tags/anchor `spec_jstr_internal_simd_memmem`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 66. `jstr_internal_io_ftw_map_callback` — `include/io.h:1351`
- Params: `int ret, int actionretval, int at_root, jstr_internal_io_ftw_state_ty on_continue`
- Draft: add required tags/anchor `spec_jstr_internal_io_ftw_map_callback`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 67. `jstr_internal_io_ftw_map_child` — `include/io.h:1386`
- Params: `jstr_internal_io_ftw_state_ty child`
- Draft: add required tags/anchor `spec_jstr_internal_io_ftw_map_child`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 68. `jstr_internal_io_ftw_walk` — `include/io.h:1422`
- Params: `struct jstr_internal_io_ftw_data *a, jstr_io_path_size_ty dirpath_len, int dirfd, jstr_internal_io_ftw_state_ty *out_state`
- Draft: add required tags/anchor `spec_jstr_internal_io_ftw_walk`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 69. `jstr_internal_itoa_digit` — `include/itoa.h:32`
- Params: `unsigned long long d`
- Draft: add required tags/anchor `spec_jstr_internal_itoa_digit`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 70. `JSTR_INTERNAL_CAST` — `include/macros.h:529`
- Params: `T, Other other`
- Draft: add required tags/anchor `spec_JSTR_INTERNAL_CAST`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 71. `JSTR_NONNULL` — `include/macros.h:888`
- Params: `(1))
JSTR_NONNULL((3))
JSTR_ATTR_FORMAT(printf, 4, 0)
JSTR_ATTR_NOINLINE
JSTR_ATTR_COLD
static int
jstr_internal_verr(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, va_list args`
- Draft: add required tags/anchor `spec_JSTR_NONNULL`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 72. `JSTR_NONNULL` — `include/macros.h:908`
- Params: `(1))
JSTR_NONNULL((3))
JSTR_ATTR_FORMAT(printf, 4, 5)
JSTR_ATTR_NOINLINE
JSTR_ATTR_COLD
static int
jstr_internal_err(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, ...`
- Draft: add required tags/anchor `spec_JSTR_NONNULL`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 73. `JSTR_NONNULL` — `include/macros.h:924`
- Params: `(1))
JSTR_NONNULL((3))
JSTR_ATTR_FORMAT(printf, 4, 5)
JSTR_ATTR_NOINLINE
JSTR_ATTR_COLD
static void
jstr_internal_errdie(const char *JSTR_RESTRICT filename, const unsigned int line, const char *JSTR_RESTRICT func, const char *JSTR_RESTRICT fmt, ...`
- Draft: add required tags/anchor `spec_JSTR_NONNULL`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 74. `jstr_internal_re_inplace_scan_guard` — `include/regex.h:246`
- Params: `const jstr_internal_inplace_it_ty *it, int *matched_at_end`
- Draft: add required tags/anchor `spec_jstr_internal_re_inplace_scan_guard`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 75. `jstr_internal_re_inplace_eflags` — `include/regex.h:280`
- Params: `const jstr_internal_inplace_it_ty *it, const char *s, const jstr_re_ty *preg, int eflags`
- Draft: add required tags/anchor `spec_jstr_internal_re_inplace_eflags`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 76. `jstr_re_verr` — `include/regex.h:353`
- Params: `jstr_re_ret_ty errcode, const jstr_re_ty *preg, const char *fmt, va_list args`
- Draft: add required tags/anchor `spec_jstr_re_verr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 77. `jstr_mempset` — `include/stdstring.h:368`
- Params: `void *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_mempset`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 78. `jstr_stpset_len` — `include/stdstring.h:385`
- Params: `char *s, int c, size_t n`
- Draft: add required tags/anchor `spec_jstr_stpset_len`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 79. `jstr_stpset` — `include/stdstring.h:404`
- Params: `char *s, int c`
- Draft: add required tags/anchor `spec_jstr_stpset`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 80. `jstr_bzero` — `include/stdstring.h:419`
- Params: `void *s, size_t n`
- Draft: add required tags/anchor `spec_jstr_bzero`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 81. `jstr_strzero` — `include/stdstring.h:434`
- Params: `char *s`
- Draft: add required tags/anchor `spec_jstr_strzero`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 82. `jstr_memnchr` — `include/stdstring.h:473`
- Params: `const void *s, int c, size_t sz, size_t n`
- Draft: add required tags/anchor `spec_jstr_memnchr`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 83. `jstr_strnchr_len` — `include/stdstring.h:492`
- Params: `const char *s, int c, size_t sz, size_t n`
- Draft: add required tags/anchor `spec_jstr_strnchr_len`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 84. `jstr_mempmove` — `include/stdstring.h:535`
- Params: `void *dst, const void *src, size_t n`
- Draft: add required tags/anchor `spec_jstr_mempmove`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 85. `jstr_strmove_len` — `include/stdstring.h:554`
- Params: `char *dst, const char *src, size_t n`
- Draft: add required tags/anchor `spec_jstr_strmove_len`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 86. `jstr_memchrnul` — `include/string.h:270`
- Params: `const void *s, int c, size_t sz`
- Draft: add required tags/anchor `spec_jstr_memchrnul`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 87. `jstr_cmpeq` — `include/string.h:503`
- Params: `const void *s1, size_t s1_len, const void *s2, size_t s2_len`
- Draft: add required tags/anchor `spec_jstr_cmpeq`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 88. `JSTR_ATTR_ACCESS` — `include/string.h:617`
- Params: `(__read_only__, 3, 4))
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int
jstr_ends_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len`
- Draft: add required tags/anchor `spec_JSTR_ATTR_ACCESS`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 89. `jstr_ends` — `include/string.h:644`
- Params: `const char *hs, const char *ne`
- Draft: add required tags/anchor `spec_jstr_ends`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 90. `JSTR_ATTR_ACCESS` — `include/string.h:764`
- Params: `(__read_only__, 3, 4))
JSTR_FUNC_PURE
static JSTR_ATTR_INLINE
int
jstr_starts_len(const char *hs, size_t hs_len, const char *ne, size_t ne_len`
- Draft: add required tags/anchor `spec_JSTR_ATTR_ACCESS`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 91. `jstr_starts` — `include/string.h:791`
- Params: `const char *hs, const char *ne`
- Draft: add required tags/anchor `spec_jstr_starts`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 92. `jstr_twoway_set_len` — `include/struct.h:57`
- Params: `jstr_twoway_ty *t, size_t len`
- Draft: add required tags/anchor `spec_jstr_twoway_set_len`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.

#### 93. `jstr_twoway_get_len` — `include/struct.h:64`
- Params: `const jstr_twoway_ty *t`
- Draft: add required tags/anchor `spec_jstr_twoway_get_len`; document nullability, ownership, bounds, error return, side effects, and thread-safety/reentrancy.
