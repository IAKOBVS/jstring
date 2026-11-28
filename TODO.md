# TODO

## High Priority (testable without mocking)

### musl/stdstring.h — remaining 45 lines (no-SIMD build for glibc, non-glibc, or undef __GLIBC__)
Status with `tests/test-nosimd.c` via `scripts/compile-nosimd` build:

| Function | Lines | Status | Why |
|:---|---|:---|:---|
| `strcasechrnul` | 14 | 🔴 uncovered | glibc routes via `strcspn` instead |
| `memspn` | 12 | 🔴 uncovered | glibc routes via native `strspn` |
| `memcspn` | 10 | 🔴 uncovered | glibc routes via native `strcspn` |
| `memrcspn` | 3 | 🔴 uncovered | routes via `strcspn` on glibc |
| `memrspn` | 2 | 🔴 uncovered | routes via `strspn` on glibc |
| `strncasechr` early-return | 2 | 🔴 uncovered | `n == 0` and single-char paths |
| `strnchr` n==0 | 1 | 🔴 uncovered | dead code in practice, but should test |
| `memrchr` n==0 in alignment | 1 | 🔴 uncovered | needs n < ALIGN at alignment step |

Covered via no-SIMD build: `memrchr` (all main paths), `memcasechr` (all paths), `strnchr` (main paths), `strncasechr` (main paths). Tests PASS.

**Possible approaches:**
1. Build with `-U__GLIBC__` to force musl fallbacks for ALL functions.
2. Or note that these musl-specific functions are only useful on musl-based systems (Alpine, etc.) and accept the gap.

### macros.h (19 lines)
- `jstr_internal_verr/err/errdie` — error-reporting functions. Only callable when `JSTR_PANIC=1` or `JSTR_DEBUG=1` at compile time. Requires recompiling the library with these flags.
- Solution: add a PANIC=1 build variant in scripts/compile + run a dedicated test.

### string.h (2 lines)
- Line 701: `ne_len == 0` path in `jstr_strcasestr_len` — unreachable in library mode (early return via `jstr_memmem` at line 692). Reachable only in `JSTR_TEST=1` mode.
- Line 1595: `to_copy = rem` in `jstr_repeat_len_unsafe_p` — only when `sz * n` doesn't divide evenly, which requires `to_copy > rem` on the last iteration. Since normal iteration always has `rem % sz == 0`, this is only reachable via integer overflow in `sz * n`.

### stdstring.h (1 line)
- Line 500: `JSTR_RETURN_ERR_P(NULL)` in `jstr_strdup_len` — only calls `jstr_errdie` with `JSTR_PANIC=1`.

### itoa.h (4 lines via test build — reported in test gcov but not library)
- 4 `JSTR_RETURN_ERR` lines — allocation failure paths, same PANIC requirement.

## Medium Priority

### musl/strstr-lt8.h — 0 lines remaining (fully covered with no-SIMD)
Coverage via `string.o` (no-SIMD build): all lt8/2/8more paths for memmem and memrmem reachable.

### musl/twoway.h — 0 lines remaining (fully covered with no-SIMD)
Coverage via `string.o` (no-SIMD build): k < memory path reachable.

### simd.h — 39 lines dead code, 2 lines now covered
Covered with `tests/test-simd-edge.c`:
- Line 188: `strncasechr` not-found after >2 VEC chunks ✓
- Line 585: `memmem` page-crossing needle (needs `mmap`) ✓

Still uncovered (never wired to API):
- `jstr_internal_simd_stpcpy` (21 lines) — dead code, never called
- `jstr_internal_simd_tolowerstr_len` (15 lines) — dead code, never called
- `jstr_internal_simd_tolowerstr_p` (12 lines) — dead code, never called
- `jstr_internal_simd_tolower_vec` (5 lines) — dead code, only called by the above

Solution: mark as intentionally uncovered, or wire the dispatch chain in `ctype.h` / `string.h`.

## Low Priority (needs malloc mocking or kernel-level mocking)

### builder.h (41 lines)
- All `JSTR_RETURN_ERR` paths for `jstr_reserve/shink/grow/reserveexactalways` — allocation failures.

### regex.h (12 lines)
- All `JSTR_RE_RETURN_ERR` paths for `regcomp`/`regexec` — allocation failures.

### replace.h (10 lines)
- All `JSTR_RETURN_ERR` paths — allocation failures in `jstr_rplc*` functions.

### io.h (107 lines remaining, down from 130)
Still uncovered:
- writev partial-write loop (5 lines) — needs kernel short-write
- Various close/fclose cleanup after error (allocation failure, read/write error propagation)
- `jstr_io_writefile/fwritefile/readfile/readfilefd` error propagation paths (close/fclose + return)
- `jstr_io_expandtildefirst` allocation failure (line 530)
- `jstr_io_appendpath_len` allocation failure (line 669)
- ENAMETOOLONG in FTW (line 963-965) — **COVERED** (oversized dirpath in test-io-ftw3.c)
- fstat failure in FTW (line 1170-1171)
- readsystem/readstdin error paths: popen failure, read error, allocation failure, pclose failure
- FTW actionretval STOP from subdir (line 1070-1072) — **COVERED**
- FTW actionretval error from subdir (line 1075-1076) — **COVERED**
- FTW recursive STOP (line 1090-1092) — **COVERED**
- FTW recursive error (line 1096-1097) — **COVERED**
- FTW symlink/non-REG-non-DIR entry (line 987-989) — **COVERED**
- FTW NONFATAL_ERR path (line 928-940) — **COVERED**
- FTW non-dir func_match without MATCHPATH (line 1224-1231) — **COVERED**
# Done

- [x] **test-twoway.c** — memmem wrapper, k < memory case
- [x] **test-io-ftw2.c** — FTW edge cases (symlink, root, NOSUBDIR)
- [x] **test-replace-error.c** — insert/rplcat overflow error paths
- [x] **Full pass on test-string-extra.c** — extra string operations
- [x] **tests/test-nosimd.c** — musl stdstring.h no-SIMD fallback test (covers `memrchr`, `memcasechr`, `strnchr`, `strncasechr`, `strstr`, `memmem`, `memrmem`, `strcasestr`)
- [x] **scripts/compile-nosimd** — build library with `-U__SSE2__ -U__AVX2__ -U__AVX512BW__ # --coverage`
- [x] **tests/test-simd-edge.c** — simd.h edge cases (strncasechr not-found across >2 VEC, memmem page-crossing needle)
- [x] **tests/test-io-extra4.c** — jstr_io_readsystem, jstr_io_readstdin, FTW edge cases (NONFATAL_ERR, non-REG-non-DIR entries, non-dir func_match, actionretval recursive STOP/error)
- [x] **tests/test-io-ftw3.c** — FTW ACTIONRETVAL correctness suite (I3/I4): file/dir SKIP_SUBTREE/SKIP_SIBLINGS/STOP, CONTINUE dir-callback recursion, NOHIDDEN/NOSTAT/STATREG/MATCHPATH, trailing slashes, non-`_len` wrapper, empty/oversized dirpath
