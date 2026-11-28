# TEST-PLAN.md — test-rigor phase for jstring

Scope: tests/harnesses/docs only. No production logic, compiler flags, or library
sources are changed. Generated artifacts stay under this repo (`build*/`) or
`/tmp/opencode`. No commits or branch operations.

## 0. Baseline and rubric

* `rg -c '@anchor' include/**/*.h` finds **84 raw** occurrences;
  `python3 docs/spec_check.py` reports **83 unique anchors** because
  `include/builder.h:46-68` contains a nested `/** ... /** ... */` block: the
  `spec_JSTR_NONNULL_builder` text sits outside a comment after the inner `*/`
  and is attached to `jstr_foreach` below it.
* Read-only review classification (baseline): **43 strict, 4 partial, 25
  shallow, 3 indirect-only, 8 no-test, 1 malformed** (84 items).
* Rubric used below:
  * `strict` — same-named direct test with assertions for a positive path, a
    negative/failure path, and boundary/edge inputs.
  * `partial` — direct test with two of those three dimensions.
  * `shallow` — direct test, essentially happy-path only (<=8 assertions).
  * `indirect-only` — no same-named test; only reachable through callers.
  * `no-test` — no direct or meaningful indirect assertion.
  * `malformed` — anchor not parsed/attached to the wrong item.
* Target: all 84 anchors parsed by `spec_check`, each preceded by its own
  contract, each with a same-named direct test exercising positive, negative
  and edge paths; 0 shallow/indirect/no-test/malformed.

## 1. Inventory, current status, and per-item gap analysis

Legend: `S` strict, `P` partial, `H` shallow, `I` indirect-only, `N` no-test,
`M` malformed. Design IDs (`D1`…`D10`) are specified in section 2.

| # | Anchor (documented item) | Location | Named test | Base | Gap: positive / negative / edge | Design |
|---|---|---|---|---|---|---|
| 1 | `JSTR_ATTR_ACCESS_builder` | `include/builder.h:60` | none (attributes on `jstr_cat`, `jstr_cat_j`) | I | macro attribute correctness only inferred; no direct call assertions | D1 |
| 2 | `JSTR_NONNULL_builder` | `include/builder.h:67` | none | M | nested comment; anchor text outside a contract, attached to `jstr_foreach` | D1 |
| 3 | `jstr_empty` | `include/builder.h:128` | `tests/builder/jstr_empty.c` | P | NULL buffer covered; no capacity/aliasing stress or long-buffer edge | D2 |
| 4 | `jstr_io_print` | `include/builder.h:417` | `tests/builder/jstr_io_print.c` | H | success only; no stdout-write-failure path or empty/large jstr edge | D2 |
| 5 | `jstr_append_unsafe` | `include/builder.h:598` | `tests/builder/jstr_append_unsafe.c` | S | broad; add overlapping-source edge if absent | D2 |
| 6 | `jstr_strset` | `include/builder.h:681` | `tests/builder/jstr_strset.c` | S | broad; keep for regression | — |
| 7 | `jstr_pushbackn_len_unsafe_p` | `include/builder.h:775` | `tests/builder/jstr_pushbackn_len_unsafe_p.c` | H | one append only; no zero-length, repeated, end-pointer edge | D2 |
| 8 | `jstr_internal_inplace_init` | `include/internal/inplace.h:74` | none | N | all iterator fields and zero-mode initialization unasserted | D3 |
| 9 | `jstr_internal_inplace_rebase` | `include/internal/inplace.h:135` | none | N | no pointer re-anchoring / unchanged-field assertions | D3 |
| 10 | `jstr_internal_inplace_stage` | `include/internal/inplace.h:187` | none | N | no prefix_len/find_len staging assertions | D3 |
| 11 | `jstr_internal_inplace_commit` | `include/internal/inplace.h:231` (**unanchored**) | none | N | no commit/copy/zero-advance assertions; anchor missing | D3 |
| 12 | `jstr_internal_inplace_commit_manual` | `include/internal/inplace.h:292` | none | N | no caller-written replacement / zero-advance assertions | D3 |
| 13 | `jstr_internal_inplace_commit_ov` | `include/internal/inplace.h:355` | none | N | no overlapping replacement assertions | D3 |
| 14 | `jstr_internal_inplace_finalize` | `include/internal/inplace.h:405` | none | N | no tail move / length publish / changed-count assertions | D3 |
| 15 | `jstr_isalpha` | `include/internal/musl/ctype.h:46` | `tests/ctype/jstr_isalpha.c`, `tests/internal/musl/jstr_isalpha.c` | S | broad ASCII/EOF coverage | — |
| 16 | `jstr_isdigit` | `include/internal/musl/ctype.h:79` | `tests/ctype/jstr_isdigit.c`, `tests/internal/musl/jstr_isdigit.c` | S | broad | — |
| 17 | `jstr_isalnum` | `include/internal/musl/ctype.h:112` | `tests/ctype/jstr_isalnum.c`, `tests/internal/musl/jstr_isalnum.c` | S | broad | — |
| 18 | `jstr_isascii` | `include/internal/musl/ctype.h:145` | `tests/ctype/jstr_isascii.c`, `tests/internal/musl/jstr_isascii.c` | S | broad | — |
| 19 | `jstr_isblank` | `include/internal/musl/ctype.h:178` | `tests/ctype/jstr_isblank.c`, `tests/internal/musl/jstr_isblank.c` | S | broad | — |
| 20 | `jstr_iscntrl` | `include/internal/musl/ctype.h:211` | `tests/ctype/jstr_iscntrl.c`, `tests/internal/musl/jstr_iscntrl.c` | S | broad | — |
| 21 | `jstr_isgraph` | `include/internal/musl/ctype.h:244` | `tests/ctype/jstr_isgraph.c`, `tests/internal/musl/jstr_isgraph.c` | S | broad | — |
| 22 | `jstr_islower` | `include/internal/musl/ctype.h:277` | `tests/ctype/jstr_islower.c`, `tests/internal/musl/jstr_islower.c` | S | broad | — |
| 23 | `jstr_isupper` | `include/internal/musl/ctype.h:310` | `tests/ctype/jstr_isupper.c`, `tests/internal/musl/jstr_isupper.c` | S | broad | — |
| 24 | `jstr_isprint` | `include/internal/musl/ctype.h:343` | `tests/ctype/jstr_isprint.c`, `tests/internal/musl/jstr_isprint.c` | S | broad | — |
| 25 | `jstr_ispunct` | `include/internal/musl/ctype.h:376` | `tests/ctype/jstr_ispunct.c`, `tests/internal/musl/jstr_ispunct.c` | S | broad | — |
| 26 | `jstr_isspace` | `include/internal/musl/ctype.h:409` | `tests/ctype/jstr_isspace.c`, `tests/internal/musl/jstr_isspace.c` | S | broad | — |
| 27 | `jstr_isxdigit` | `include/internal/musl/ctype.h:442` | `tests/ctype/jstr_isxdigit.c`, `tests/internal/musl/jstr_isxdigit.c` | S | broad | — |
| 28 | `jstr_tolower` | `include/internal/musl/ctype.h:475` | `tests/ctype/jstr_tolower.c`, `tests/internal/musl/jstr_tolower.c` | S | broad | — |
| 29 | `jstr_toupper` | `include/internal/musl/ctype.h:508` | `tests/ctype/jstr_toupper.c`, `tests/internal/musl/jstr_toupper.c` | S | broad | — |
| 30 | `jstr_internal_memrchr_musl` | `include/internal/musl/stdstring.h:55` | `tests/internal/musl/jstr_internal_memrchr_musl.c` | H | 4 asserts; no length-0/start/end/overlap sweep | D4 |
| 31 | `jstr_internal_strcasechrnul_musl` | `include/internal/musl/stdstring.h:108` | `tests/internal/musl/jstr_internal_strcasechrnul_musl.c` | H | 3 asserts; no case/non-ASCII/NUL sweep | D4 |
| 32 | `jstr_internal_memcasechr_musl` | `include/internal/musl/stdstring.h:158` | `tests/internal/musl/jstr_internal_memcasechr_musl.c` | H | 4 asserts; no n=0/all-miss/high-byte sweep | D4 |
| 33 | `jstr_internal_strnchr_musl` | `include/internal/musl/stdstring.h:213` | `tests/internal/musl/jstr_internal_strnchr_musl.c` | H | 8 asserts; no NUL-before-n/aligned sweep | D4 |
| 34 | `jstr_internal_strncasechr_musl` | `include/internal/musl/stdstring.h:265` | `tests/internal/musl/jstr_internal_strncasechr_musl.c` | H | 7 asserts; no case-fold boundary sweep | D4 |
| 35 | `jstr_internal_memspn_musl` | `include/internal/musl/stdstring.h:323` | `tests/internal/musl/jstr_internal_memspn_musl.c` | H | 8 asserts; no empty-set/full-match sweep | D4 |
| 36 | `jstr_internal_memcspn_musl` | `include/internal/musl/stdstring.h:369` | `tests/internal/musl/jstr_internal_memcspn_musl.c` | H | 7 asserts; no n=0/empty-reject sweep | D4 |
| 37 | `jstr_internal_memrspn_musl` | `include/internal/musl/stdstring.h:415` | `tests/internal/musl/jstr_internal_memrspn_musl.c` | H | 5 asserts; no reverse boundary sweep | D4 |
| 38 | `jstr_internal_memrcspn_musl` | `include/internal/musl/stdstring.h:461` | `tests/internal/musl/jstr_internal_memrcspn_musl.c` | H | 5 asserts; no reverse boundary sweep | D4 |
| 39 | `JSTR_CONCAT` | `include/internal/musl/strstr-lt8.h:195` | `tests/macros/JSTR_CONCAT.c` | H | 1 assert; no token-paste arity/empty/expansion cases | D1 |
| 40 | `JSTR_CONCAT_twoway` | `include/internal/musl/twoway.h:158` | none | I | macro only used indirectly by twoway helpers | D5 |
| 41 | `JSTR_INTERNAL_MUSL_FUNC_NAME` | `include/internal/musl/twoway.h:260` | none | I | generated names only exercised indirectly | D5 |
| 42 | `jstr_internal_simd_stpcpy` | `include/internal/simd.h:135` | `tests/internal/simd/jstr_internal_simd_stpcpy.c` | H | 4 asserts; no width sweep/alignment | D6 |
| 43 | `jstr_internal_simd_strncasechr` | `include/internal/simd.h:204` | `tests/internal/simd/jstr_internal_simd_strncasechr.c` | S | 14 asserts with length sweep | — |
| 44 | `jstr_internal_simd_strnchr` | `include/internal/simd.h:277` | `tests/internal/simd/jstr_internal_simd_strnchr.c` | S | 12 asserts with length sweep | — |
| 45 | `jstr_internal_simd_strchrnul` | `include/internal/simd.h:345` | `tests/internal/simd/jstr_internal_simd_strchrnul.c` | H | 3 asserts; no width sweep | D6 |
| 46 | `jstr_internal_simd_strchr` | `include/internal/simd.h:399` | `tests/internal/simd/jstr_internal_simd_strchr.c` | H | wrong guard `JSTR_HAVENT_STRCHRNUL_SIMD`; 4 asserts | D6 |
| 47 | `jstr_internal_simd_strcasechrnul` | `include/internal/simd.h:436` | `tests/internal/simd/jstr_internal_simd_strcasechrnul.c` | S | property sweep already present | — |
| 48 | `jstr_internal_simd_strcasechr` | `include/internal/simd.h:493` | `tests/internal/simd/jstr_internal_simd_strcasechr.c` | H | 3 asserts; no sweep | D6 |
| 49 | `jstr_internal_simd_memcasechr` | `include/internal/simd.h:531` | `tests/internal/simd/jstr_internal_simd_memcasechr.c` | H | 4 asserts; no sweep | D6 |
| 50 | `jstr_internal_simd_memrchr` | `include/internal/simd.h:606` | `tests/internal/simd/jstr_internal_simd_memrchr.c` | H | 4 asserts; no sweep | D6 |
| 51 | `jstr_internal_simd_countchr_len` | `include/internal/simd.h:714` | `tests/internal/simd/jstr_internal_simd_countchr_len.c` | H | 3 asserts; no sweep | D6 |
| 52 | `jstr_internal_simd_tolower_vec` | `include/internal/simd.h:767` | `tests/internal/simd/jstr_internal_simd_tolower_vec.c` | S | property sweep present | — |
| 53 | `jstr_internal_simd_tolowerstr_len` | `include/internal/simd.h:804` | `tests/internal/simd/jstr_internal_simd_tolowerstr_len.c` | S | property sweep present | — |
| 54 | `jstr_internal_simd_tolowerstr_p` | `include/internal/simd.h:847` | `tests/internal/simd/jstr_internal_simd_tolowerstr_p.c` | H | 3 asserts; no boundary sweep | D6 |
| 55 | `jstr_internal_simd_toupper_vec` | `include/internal/simd.h:891` | `tests/internal/simd/jstr_internal_simd_toupper_vec.c` | S | property sweep present | — |
| 56 | `jstr_internal_simd_toupperstr_len` | `include/internal/simd.h:932` | `tests/internal/simd/jstr_internal_simd_toupperstr_len.c` | S | property sweep present | — |
| 57 | `jstr_internal_simd_toupperstr_p` | `include/internal/simd.h:975` | `tests/internal/simd/jstr_internal_simd_toupperstr_p.c` | H | 3 asserts; no boundary sweep | D6 |
| 58 | `jstr_internal_simd_memmem` | `include/internal/simd.h:1042` | `tests/internal/simd/jstr_internal_simd_memmem.c` | H | 5 asserts; no needle-length/width sweep | D6 |
| 59 | `jstr_internal_io_ftw_state_ty` | `include/io.h:1304` | none | H | type only exercised via ftw callers | D7 |
| 60 | `jstr_internal_io_ftw_map_callback` | `include/io.h:1330` | none | H | callback mapping indirectly exercised | D7 |
| 61 | `jstr_internal_io_ftw_map_child` | `include/io.h:1371` | none | I | indirect via `jstr_io_ftw` | D7 |
| 62 | `jstr_internal_io_ftw_walk` | `include/io.h:1399` | none | I | indirect via `jstr_io_ftw` | D7 |
| 63 | `jstr_internal_io_ftw_len` | `include/io.h:1617` | `tests/io/jstr_internal_io_ftw_len.c` | H | 4 asserts; no path-length limit/failure case | D7 |
| 64 | `jstr_internal_itoa_digit` | `include/itoa.h:43` | `tests/itoa/jstr_internal_itoa_digit.c` | H | 4 asserts; no radix 2/8/16/36 or max-value edge | D8 |
| 65 | `JSTR_INTERNAL_CAST` | `include/macros.h:540` | `tests/macros/JSTR_INTERNAL_CAST.c` | H | 1 assert; no C++ vs C behavior coverage | D1 |
| 66 | `JSTR_NONNULL` | `include/macros.h:949` | `tests/macros/JSTR_NONNULL.c` | H | 1 assert; no multi-index/order cases | D1 |
| 67 | `jstr_internal_re_inplace_scan_guard` | `include/regex.h:257` | none | N | no break/continue/overrun assertions | D9 |
| 68 | `jstr_internal_re_inplace_eflags` | `include/regex.h:305` | none | N | no NOTBOL/cflag/eflag combination assertions | D9 |
| 69 | `jstr_re_verr` | `include/regex.h:392` | `tests/regex/jstr_re_verr.c` | S | RCHECK coverage of success and write failure | — |
| 70 | `jstr_mempset` | `include/stdstring.h:379` | `tests/stdstring/jstr_mempset.c` | H | 3 asserts; no n=0/overlap/return-pointer edge | D10 |
| 71 | `jstr_stpset_len` | `include/stdstring.h:410` | `tests/stdstring/jstr_stpset_len.c` | S | broad | — |
| 72 | `jstr_stpset` | `include/stdstring.h:443` | `tests/stdstring/jstr_stpset.c` | H | 3 asserts; no n=0/empty edge | D10 |
| 73 | `jstr_bzero` | `include/stdstring.h:472` | `tests/stdstring/jstr_bzero.c` | S | broad | — |
| 74 | `jstr_strzero` | `include/stdstring.h:501` | `tests/stdstring/jstr_strzero.c` | S | broad | — |
| 75 | `jstr_memnchr` | `include/stdstring.h:554` | `tests/stdstring/jstr_memnchr.c` | H | 5 asserts; no n=0/high-byte/middle sweep | D10 |
| 76 | `jstr_strnchr_len` | `include/stdstring.h:587` | `tests/stdstring/jstr_strnchr_len.c` | S | broad | — |
| 77 | `jstr_mempmove` | `include/stdstring.h:644` | `tests/stdstring/jstr_mempmove.c` | H | 3 asserts; no overlapping n=0/full-overlap edge | D10 |
| 78 | `jstr_strmove_len` | `include/stdstring.h:677` | `tests/stdstring/jstr_strmove_len.c`, `tests/io/jstr_strmove_len.c` | S | broad | — |
| 79 | `JSTR_ATTR_ACCESS_string` | `include/string.h:70` | none (macro inside `jstr_strchrnul` body) | I | no observable assertion of access-range attribute | D1 |
| 80 | `jstr_memchrnul` | `include/string.h:293` | `tests/string/jstr_memchrnul.c` | S | broad | — |
| 81 | `jstr_cmpeq` | `include/string.h:540` | `tests/string/jstr_cmpeq.c` | H | 3 asserts; no unequal/prefix/empty edge | D8 |
| 82 | `jstr_ends` | `include/string.h:695` | `tests/string/jstr_ends.c` | H | 3 asserts; no longer-suffix/empty/NULL edge | D8 |
| 83 | `jstr_starts` | `include/string.h:857` | `tests/string/jstr_starts.c` | H | 3 asserts; no longer-prefix/empty/NULL edge | D8 |
| 84 | `jstr_twoway_set_len` | `include/struct.h:68` | none | I | indirect via twoway helpers | D5 |
| 85 | `jstr_twoway_get_len` | `include/struct.h:89` | none | I | indirect via twoway helpers | D5 |

Note: row 11 (`jstr_internal_inplace_commit`) is the unanchored helper: 85 raw
lines/items are listed because the missing anchor must be added (84 raw anchors
today, 85 items after the repair). Also missing same-named tests for
`jstr_internal_verr`, `jstr_internal_err`, and `jstr_internal_errdie`
(error-reporting functions in `include/macros.h`, no anchors) are covered by D1.

## 2. Concrete test designs

**D1 — macros / annotation attributes.** Add `tests/builder/JSTR_ATTR_ACCESS_builder.c`
and `tests/builder/JSTR_NONNULL_builder.c`: call `jstr_cat`/`jstr_cat_j` with a
valid arg array and assert resulting bytes/size, with `nargs == 0` as the
negative/no-op path and empty chunk plus NULL `ptr`/zero size as edge. Strengthen
`tests/macros/JSTR_ATTR_ACCESS.c`, `JSTR_NONNULL.c`, `JSTR_INTERNAL_CAST.c`,
`JSTR_CONCAT.c`, and `JSTR_STRING.c` with multi-index and macro-expansion cases
using `assert()` only. Add `tests/macros/jstr_internal_verr.c`,
`jstr_internal_err.c`, `jstr_internal_errdie.c`: redirect stderr with `tmpfile`
+ `dup2`, assert formatted message, return value, and (for `errdie`) child-process
`exit` status via `fork`/`waitpid`; assert NULL/missing-input edge where the
contract permits. For `JSTR_ATTR_ACCESS_string`, add
`tests/string/JSTR_ATTR_ACCESS_string.c` exercising `jstr_strchrnul` found,
not-found and `c == '\0'` paths under all three implementation branches.

**D2 — builder shallow suites.** `jstr_empty`: add large buffer with nonzero
tail, repeated empty, and size-only case. `jstr_io_print`: capture stdout with
`tmpfile`/`dup2`, assert exact bytes for non-empty, empty jstr, and closed-stdout
failure (`JSTR_RET_ERR`). `jstr_append_unsafe`: add overlapping source edge.
`jstr_pushbackn_len_unsafe_p`: assert returned end pointer and bytes for
zero-length, single and multi-byte appends at capacity boundary.

**D3 — inplace helpers.** Add seven same-named files under
`tests/internal/inplace/` (including `jstr_internal_inplace_commit.c`). Tests
compile with `-DJSTR_IMPLEMENTATION=1 -include build/include/jstr/jstr.h`
(like `tests/impl`) or by including `internal/inplace.h` directly via
`../../test.h`, whichever the suite build accepts. Each test initializes a real
`jstr_internal_inplace_it_ty` over a stack buffer, calls the helper, and asserts
every documented postcondition: `init` (all fields, `prev_zero`, `zero` modes),
`rebase` (moved base keeps logical offsets, all other fields unchanged),
`stage` (`find_len`, `prefix_len`, no cursor movement), `commit` (prefix move,
replacement copy, cursor advances, zero-advance one-byte copy,
`matched_at_end`), `commit_manual` (caller-written replacement, no copy, same
cursor rules), `commit_ov` (overlapping replacement via `jstr_mempmove`, no
zero-advance), `finalize` (tail copy, `*sz` published, changed count returned).
Negative/edge cases: zero-length match at end, match at start, `dst == src`,
overlap left/right, full/empty tail.

**D4 — musl mem\*spn and friends.** Extend each of the nine
`tests/internal/musl/jstr_internal_*_musl.c` files with a table-driven sweep
over lengths `{0,1,2,15,16,17,31,32,33,64,65}` and two alignments, comparing
against a tiny local scalar reference; include empty accept/reject set, all-byte
match, no-byte match, embedded NUL and high-byte (0x80/0xFF) cases.

**D5 — twoway macros and struct helpers.** Add `tests/internal/musl/JSTR_CONCAT_twoway.c`
and `JSTR_INTERNAL_MUSL_FUNC_NAME.c` asserting concrete token-pasted identifiers
are callable (e.g., call the generated `twoway` function name through the macro)
and produce expected needle length/position. Add `tests/struct/jstr_twoway_set_len.c`
and `jstr_twoway_get_len.c`: set/get 0, 1, 4096 and `SIZE_MAX`-style large values,
round-trip, and assert the state is stored in the documented 4096-byte object.

**D6 — SIMD helpers.** Fix `tests/internal/simd/jstr_internal_simd_strchr.c`
guard (remove the wrong `JSTR_HAVENT_STRCHRNUL_SIMD`; use the actual strchr guard
or no guard where the helper is unconditional). For the twelve shallow SIMD
suites, reuse `tests/rigor.h`: deterministic length sweep (`rigor_lens` trimmed
when not `JSTR_TEST_SLOW`), two pointer alignments, needle at first/middle/last,
miss, `c == '\0'`, 0x80/0xFF, and compare pointer/index/byte/count results
against a local scalar reference with `assert()`. Keep each suite's own guard.

**D7 — ftw internals.** Add same-named test files under `tests/io/` for
`jstr_internal_io_ftw_state_ty`, `..._map_callback`, `..._map_child`, `..._walk`.
Use a `mkdtemp` fixture (`_POSIX_C_SOURCE 200809L` before includes) with a small
tree (regular file, subdir, symlink) and assert callback counts/paths for
`REG|DIR`, `REG` only, and no flags; add path-length-limit and non-directory
failure cases to `jstr_internal_io_ftw_len.c`.

**D8 — itoa/string shallow.** `jstr_internal_itoa_digit`: assert digit output for
radix 2/8/10/16/36, values 0, 1, base-1, and `SIZE_MAX`. `jstr_cmpeq`,
`jstr_ends`, `jstr_starts`: assert equal and unequal inputs, suffix/prefix longer
than the string, empty needle, embedded NUL using `_len` variants where present,
and NULL-invalid inputs only where the contract defines them.

**D9 — regex in-place helpers.** Add `tests/regex/jstr_internal_re_inplace_scan_guard.c`
and `..._eflags.c`. Build an iterator with `jstr_internal_inplace_init`, set
`src_e`/`end`/`prev_zero`, and assert: guard returns 1 only at end with
`prev_zero == 0`, sets `*matched_at_end`, returns 1 for `src_e > end`, returns 0
mid-buffer; eflags ORs `REG_NOTBOL` only when `s[offset]` follows a newline and
`REG_NEWLINE` is in `cflags`, preserves caller flags, and is a no-op at offset 0.

**D10 — stdstring shallow.** Extend `jstr_mempset`, `jstr_stpset`, `jstr_memnchr`,
`jstr_mempmove` with n=0, one-byte, alignment sweep, overlapping left/right,
return-pointer equality, and 0x00/0xFF fill byte cases; compare with libc
`memset`/`memchr`/`memmove` via `assert()`.

**D11 — integration (phase 3).** Add `tests/integration/simd_nosimd_differential.c`
that runs deterministic pseudo-random operations (`jstr_strchr`, `jstr_strstr`,
`jstr_memmem`, `jstr_append`/`jstr_cat`, `jstr_tolowerstr*`, `jstr_rmchr*`,
`jstr_rplc*`) over boundary lengths and prints one line per case: operation id,
inputs digest, result offset/length, output bytes digest. Add
`scripts/test-simd-differential` to build `build/` and `build-nosimd/` (via
`./compile` and `./scripts/compile-nosimd`), compile the same source twice
(SIMD headers/lib vs no-SIMD headers/lib per AGENTS.md), run both, and fail on
any output difference; wire it into `scripts/test-all` as one extra scenario.

**D12 — make test rule.** Reproduce the pre-existing missing test-object rule
with `make testbuild`/`make test TESTS=<one>` and add the minimal missing rule
or prerequisite in the Makefile test-target section (no production compiler
flag changes), then confirm `make test TESTS=<one> ...` runs suites.

## 3. Verification plan

1. `python3 docs/spec_check.py` — expect 84 (85 after the new commit anchor) unique
   anchors, no errors.
2. `./compile && ./test-check-fail <new-test-filters>` — new suites pass in all
   four variants.
3. `make test TESTS=<one>` — suites actually execute.
4. `./scripts/test-simd-differential` — SIMD and no-SIMD output streams match.
5. `./test` then `./scripts/test-all` if feasible; report any environmental skips.
6. Final audit re-run of the inventory script and classification counts.

## 4. Final status

- `python3 docs/spec_check.py`: 85 unique anchors.
- Inventory: 85 documented items, 85 same-named direct tests, no missing or
  malformed anchors.
- Classification: 85 strict, 0 partial, 0 shallow, 0 indirect-only, 0 no-test,
  0 malformed. Compile-time-only macros are strict via direct expansion/behavior,
  alternative-form, and boundary/edge assertions; a runtime negative case is
  not applicable where passing NULL would be undefined behavior.
- `./test-check-fail`: all test variants passed.
- `./scripts/test-all --no-clean`: OK (default, ASan+UBSan, TSan+UBSan,
  SIMD/no-SIMD differential, runner selftest).
- `make test TESTS=jstr_err`: suites executed and passed in all four variants.
- Detailed before/after table: `/tmp/opencode/jstr_rigor_final_report.md`.
