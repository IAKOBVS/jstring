# Codebase Review — jstring (2026-08-23)

Findings from a full-codebase exploration: correctness bugs, performance
opportunities, test gaps, build-system issues, doc drift, and API/feature
suggestions. Each item carries a `file:line` reference. Per the repo's TDD
rule, **write a failing test before fixing anything below**.

Severity legend: 🔴 critical/correctness · 🟠 high · 🟡 medium · ⚪ low/cosmetic

---

## 1. Bugs & correctness (highest priority)

### 1.1 Confirmed / high-confidence bugs

| # | Sev | Issue | Location |
|:--|:--|:--|:--|
| B1 | 🟠 | `jstr_strstr_comp` uses sequential `if`s, not an `else if` chain: OOB reads of `ne[1]`/`ne[2]` for short needles; stray `else` runs `musl_comp`, overwriting the table length with a shift value → corrupts `jstr_count`. This is also OPTIMIZATIONS.md item **1a**. | `include/string.h:853-864` |
| B2 | 🔴 | `countudigits`: `sizeof(T)/10` evaluates to 0 for base 10/16 and the thousand-separator term uses `number/3` instead of digits/3 → `_SAFE` itoa wrappers under-reserve → potential heap overflow once capacity slack is exhausted. | `include/itoa.h:26-48, 228-236` |
| B3 | 🟠 | `jstr_at` debug macro comma-operator precedence: expression always yields `(j)->data`, discarding the index; assert only fires when `i > size`. Breaks every `JSTR_DEBUG=1` build — which is never tested today. | `include/builder.h:44-46` |
| B4 | 🟠 | `jstr_assignnchr` with `n < *sz`: memsets prefix but leaves stale tail, keeps old `*sz`, writes no NUL at `n` (sibling `assign_len` truncates + terminates correctly). | `include/builder.h:376-392` |
| B5 | 🟡 | Hand-rolled `vsprintf_maxlen` fallback: plain widths like `%10d` ignored (`is_pad` unset) → undercount → overflow in asprintf path; shared `get_arg:` does `va_arg(ap, void *)` for int/double (UB); function ≈230 lines needing refactor regardless. Only active when the system-vsnprintf fallback is used. | `include/builder.h:634-870` |
| B6 | 🟡 | Signed `_SAFE` itoa negates before unsigned cast: `(unsigned T)-number` is UB at `INT_MIN`/`LLONG_MIN`. | `include/itoa.h:254, 298` |
| B7 | 🟡 | `simd_stpcpy` / `simd_tolowerstr_p` loop condition inverted (loops *while* block contains zero bytes) → stores past NUL, OOB reads. Currently dead code — but wiring them up (item 2/3a/3b of OPTIMIZATIONS.md) without fixing this would ship the bug. | `include/internal/simd.h:119-140, 493-507` |
| B8 | ⚪ | `jstr_strncasecmpeq` fallback compares before testing `n`, reading one byte past the region. | `include/stdstring.h:58-71` |
| B9 | ⚪ | `jstr_linenext_len` / `linenextnul_len` dereference `*(start+1)` which may be one-past-`end` (mem-style contract broken). | `include/string.h:1251-1256, 1280-1288` |
| B10 | ⚪ | Size-math overflow family: `reservealways` doubling wraps/infinite-loops for `new_cap > SIZE_MAX/2`; `total = sz*n` in repeat; `malloc(n+1)` in strdup_len unchecked. | `include/builder.h:145-147`, `replace.h:1374`, `string.h:1569`, `stdstring.h:468` |
| B11 | 🟡 | `simd_memrchr` computes `p = s + n - VEC_SIZE` (underflow for `n < 16`) then does aligned loads below the allocation; masked by a `no_sanitize` attribute so ASan never sees it. | `include/internal/simd.h:363-392` |

### 1.2 regex.h — backreference engine

| # | Sev | Issue | Location |
|:--|:--|:--|:--|
| R1 | 🔴 | OOB read in backref parser when replacement ends with `\`: `*(p+1)` peeked without checking `p+1 < rplc_e`; if the adjacent heap byte is a digit, returned pointer exceeds the buffer and downstream strlen/capacity math scans past the end. Same missing-bounds pattern in the copy loop (`c = *(rplc+1)` after finding `\` at `rplc_e-1`). | `include/regex.h:621-672` (peek at 632, 661) |
| R2 | 🟠 | Uninitialized `rm[]` group access: replacement may reference `\5` while caller passed `nmatch=3` (or compiled with `REG_NOSUB`) → uninitialized stack read drives memcpy lengths. Guard is `JSTR_ASSERT_DEBUG`-only (compiled out in release). | `include/regex.h:593-594, 662-664, 717` |
| R3 | 🟠 | Root cause of root-file TODO bug (`rplc '.*' 'hello'` on `""` yields `""` instead of `"hello"`): empty-haystack search forces `REG_STARTEND` window `{0,0}`; glibc `regexec` returns NOMATCH for epsilon patterns on zero-width windows → 0 replacements. Fix: special-case `*sz == 0 && start_idx == 0` to attempt one plain `regexec`. Note tests/test-regex-remove.c:209-222 "pass" by coincidence of the same behavior. | `include/regex.h:283-291, 536-545, 698-716` |
| R4 | 🟡 | `rplcbackrefstrlen` returns `(size_t)-1` as error but callers assign it straight into a length variable that flows into `new_cap += len - find_len` (wraps modulo 2^64). Errors must not be encoded as lengths. | `include/regex.h:589, 753-760` |
| R5 | ⚪ | Multi-digit backrefs unsupported (`\10` parses as group 1 + literal `'0'`); `\0` whole-match semantics undocumented in headers. | `include/regex.h:590-594, 661-664` |

### 1.3 io.h

| # | Sev | Issue | Location |
|:--|:--|:--|:--|
| I1 | 🟠 | `jstr_io_readstdin` treats short `read()` as EOF (`if (read_sz < requested_sz) break`) → silent truncation on slow pipes/signals; no EINTR retry anywhere in io.h. Compare the correct pread loop in readfile. | `include/io.h:618-631` (vs correct loop at 452-463) |
| I2 | 🟠 | ftw follows directory symlinks (`openat` without `O_NOFOLLOW`, no depth cap, no cycle detection) → symlink-to-ancestor causes infinite recursion / stack exhaustion. No physical (lstat/FTW_PHYS) traversal mode exists. | `include/io.h:792-797, 1089-1090, 1171` |
| I3 | 🟡 | ~~`SKIP_SUBTREE` returned from a directory callback executes `break`, aborting sibling iteration too — diverges from glibc `FTW_ACTIONRETVAL` semantics. File-entry handler gets it right.~~ **FIXED**: dir callback now `CONTINUE`→recurse, `SKIP_SUBTREE`→`next_entry`, `SKIP_SIBLINGS`→`break`; tested in `tests/test-io-ftw3.c`. | `include/io.h:1066-1074` (vs 1037) |
| I4 | 🟡 | ~~`JSTR_IO_FTW_RET_STOP == 0` collides with `JSTR_RET_SUCC == 0` — early stop indistinguishable from success.~~ **FIXED**: stop now recorded via `action_stop` in the walk data instead of the return value; recursive frames propagate it and exit SUCC; tested in `tests/test-io-ftw3.c` (STOP from file/dir callbacks, §13/14). Non-dir exit still propagates arbitrary callback returns (documented). | `include/io.h:712 vs macros.h:39-40; 1043, 1073, 1094, 1191, 1237` |
| I5 | 🟡 | `readdir` errors indistinguishable from end-of-directory (no errno clearing/check) → partial traversal returns SUCC. Classic fix: `errno = 0` before loop, check after NULL. | `include/io.h:945` |
| I6 | 🟡 | Readers size buffer once via stat/lseek then read exactly that many bytes: file grown between stat and read → success with silently truncated contents (TOCTOU). | `include/io.h:303-305, 337-343, 439-468` |
| I7 | 🟡 | `writefile*` silently appends `'\n'` when payload doesn't end in one — data mutation surprise; corrupts binary output. Should be opt-in (`writefileln`). | `include/io.h:163, 199-204, 243` |
| I8 | 🟡 | `expandtildefirst("~")` with multi-char `$HOME` leaves result unterminated: moves 0 bytes so NUL stays at index 1 while home is copied over it (`_unsafe` twin computes `remaining` including NUL correctly). | `include/io.h:522-540` (vs 506) |
| I9 | ⚪ | Pedantic UB: `end = dirpath + dirpath_len` computed before NULL-check of `memrchr` result. Also `(void)fname;` after `return` at io.h:344; dead `fread == -1` check at io.h:571. | `include/io.h:1226-1227` |
| I10 | 🟡 | USE_ATFILE divergence (documented in AGENTS.md): shipped `.so` builds with `USE_ATFILE=0`, tests compile `USE_ATFILE=1`. Concrete behavioral split: unreadable subdirectory is silently skipped (any errno) under ATFILE, but invokes the callback and continues under non-ATFILE; different root-type detection paths. Tests validate code users never run. Fix: force via config macro or build library both ways in CI. | `include/io.h:751-755, 927-943, 1089, 1158, 1170-1177` |

### 1.4 replace.h

| # | Sev | Issue | Location |
|:--|:--|:--|:--|
| P-B1 | 🟡 | `jstr_place_len`: `at + src_len > *sz` can wrap for pathological values near SIZE_MAX, skipping the reserve → OOB memcpy. Cheap hardening with checked-add. | `include/replace.h:1311` |
| P-B2 | 🟡 | `jstr_rplcn_len_from_exec`: `new_size = *sz + changed * (rplc_len - find_len)` can wrap on absurd inputs; memmoves then run undersized. | `include/replace.h:1073` |

---

## 2. Performance opportunities

### 2.1 Optimization status scoreboard (from OPTIMIZATIONS.md)

40 tracked items: **3 implemented** (1b, 5f, 11c), **4 partial** (8b, 8c, 9d, 12),
**33 not started**.

Top unimplemented items by expected value:

| Item | Title | Est. gain | Where |
|:--|:--|:--|:--|
| **6b** | `insertafterallchr` single-alloc two-pass | measured **~900x** slower than siblings today | `include/replace.h:141-153` (per-match insert/memmove) |
| **3a/3b** | Wire SIMD `tolowerstr_len/_p` dispatch | 300–1500% est. | scalar loops at `ctype.h:32-53`; functions already written at `simd.h:476-507` but never called (**and currently buggy — B7**) |
| **2/3c** | Wire/remove dead SIMD funcs (stpcpy, strchr, strcasechr…) | 50–200% | `internal/simd.h:119,263,305` — zero external callers |
| **1a** | `strstr_comp` else-if chain (= bug B1) | 15–30% + correctness | `string.h:856-863` |
| **5a–5e** | Quick strlen wins: rmspn_from redundant strlen; trimstart → strchrnul; jstr_debug uses size; strset double-scan; strtok_ne per-call strlen | 10–100% each, 1–3 line diffs each | `replace.h:282`, `string.h:1462`, `builder.h:81`, `builder.h:358`, `string.h:1531` |
| **7a** | memmem SIMD pre-filter for long needles | 20–100% | `string.h:463-466` falls straight to musl twoway |
| **7d/7e** | rev/revcpy + `*_inv` SIMD | 100–1500% | `string.h:1318-1324`, `1008-1075` byte loops |
| **9c** | Overflow builtins (`__builtin_add_overflow`) in capacity math | correctness | `regex.h:720`, `io.h:587`, `builder.h:145-147` |

Full per-item table:

<details>
<summary>All 40 items</summary>

| Item | Title | Status | Evidence |
|:--|:--|:--|:--|
| 1a | strstr_comp if/else chain | NOT (= bug B1) | string.h:856-863 |
| 1b | memrchr path in memrcspn | IMPLEMENTED | internal/musl/stdstring.h:254-263; commit 9f960d41 |
| 2 | Wire/remove 5 dead SIMD funcs | NOT | simd.h:119,464-524 zero callers |
| 3a | tolowerstr_len SIMD | NOT | ctype.h:47-53; simd.h:476 unreferenced |
| 3b | tolowerstr_p SIMD | NOT | ctype.h:32-41; simd.h:495 unreferenced |
| 3c | stpcpy SIMD | NOT | string.h:172-180 uses libc; simd.h:119 dead |
| 3d | Explicit SIMD strcpy_len | NOT | ctype.h:70-117 auto-vectorize comments only |
| 4 | ARM NEON support | NOT | macros-arch.h:14 detection only |
| 5a | rmspn_from redundant strlen | NOT | replace.h:282 |
| 5b | trimstart → strchrnul | NOT | string.h:1462 |
| 5c | jstr_debug redundant strlen | NOT | builder.h:81 |
| 5d | strset double-scan | NOT | builder.h:358-361 |
| 5e | strtok_ne strlen per call | NOT | string.h:1531 |
| 5f | cat double-iterate args | IMPLEMENTED | builder.h:274-291 array API; commit 9f960d41 |
| 5g | countchr scalar fallback | NOT | string.h:1117-1120 |
| 6a | Growth factor configurable | NOT | builder.h:32 `JSTR_GROWTH 2` hardcoded |
| 6b | insertafterallchr single alloc | NOT (~900x measured) | replace.h:144-151 |
| 6c | Batch memmove in replace | NOT | replace.h:42-60; TODO comment :62 |
| 7a | memmem SIMD pre-filter | NOT | string.h:463-466 |
| 7b | Twoway word-at-a-time | NOT | musl/twoway.h:200,207 byte compares |
| 7c | SIMD memspn/memcspn | NOT (measured −65%, inverted!) | musl/stdstring.h:188-224 byteset |
| 7d | rev/revcpy SIMD | NOT | string.h:1318-1324 |
| 7e | `*_inv` SIMD | NOT | string.h:1008,1041,1075 |
| 7f | Combined tolower+search casestr | IMPLEMENTED (by design) | string.h:685-691 |
| 8a | restrict on compare funcs | NOT | stdstring.h:58,107,214 |
| 8b | ATTR_ACCESS annotations | PARTIAL | string.h yes; ctype.h named fns no |
| 8c | NONNULL on `_j` wrappers | PARTIAL | macros.h:861-872; gen_func.py:34,257 |
| 8d | NOINLINE large SIMD funcs | NOT | zero noinline in simd.h |
| 9a | `__builtin_memcmp` | NOT | zero matches |
| 9b | ARM ctz/clz/popcount | NOT | no NEON section |
| 9c | Overflow builtins | NOT | regex.h:720, io.h:587 |
| 9d | Consistent likely/unlikely | PARTIAL | widespread but not uniform |
| 10a | jstr_from_cstr ctor | NOT | zero matches |
| 10b | Document `_j` convention | NOT | absent from README/AGENTS conventions |
| 10c | Unified error returns | NOT | negative/NULL/(size_t)-1 mix persists |
| 10d | Single-header amalgamation | NOT | no script |
| 11a | -march=native default | n/a by design | compile-native exists |
| 11b | UBSan/MemSan test variants | NOT | scripts/test ASan only |
| 11c | Parallel coverage | IMPLEMENTED (doc stale) | scripts/coverage xargs -P |
| 12 | Missing benchmarks/glibc compare | PARTIAL | countchr rows missing from docs |

</details>

### 2.2 Additional perf findings (not in OPTIMIZATIONS.md)

| # | Issue | Location |
|:--|:--|:--|
| PF1 | `jstr_memrmem` O(m·n) by admission; no reverse twoway strategy | `string.h:605-633` |
| PF2 | asprintf/sprintf assign family uses `reserveexact` per call → realloc churn | `builder.h:906, 935` |
| PF3 | Shrink path of rplcn does per-match tail memmove (quadratic); grow path already two-pass | `replace.h:1029-1045` (vs 1053-1061) |
| PF4 | `trimstart_p`: isspace scan + strlen + move = 3 passes; duplicated logic between trimstart/trimstart_p | `string.h:1435-1466` |
| PF5 | 4096-byte `jstr_twoway_ty` passed by value at comp sites | `struct.h:45-47` |
| PF6 | `tolowerstrcpy_len` always writes trailing NUL, blocking batch use; no `_mem` siblings | `ctype.h:70-117` |
| PF7 | Regex removal/replacement engines do per-match tail memmove (quadratic) like 6b | `regex.h:444, 778` |

---

## 3. Test suite gaps

Suite is strong on happy-path differential testing (naive-oracle style, 1400+
asserts), structurally blind in three directions:

1. **Binary inputs**: fuzz generators are printable-ASCII-only —
   `GEN_BINARY` mode body is `#if 0`'d (`tests/fuzz-shared.h:38-48`). No
   embedded-NUL fuzzing anywhere despite the char\*/void\* contract being the
   library's central caveat.
2. **Error paths**: zero allocation-failure injection; reserve/realloc-failure
   branches (~65 lines across builder/regex/replace/itoa per AGENTS.md coverage
   priorities) unreachable.
3. **Build variants**: `JSTR_DEBUG=1` never built/tested (hides B3);
   `JSTR_PANIC=1` untested by admission (`tests/test-error-report.c:12-21`);
   AGENTS.md claims 4 test variants but scripts/test runs only 2.

Public API never referenced directly by any test:

- string.h: `memmem_exec`, `revcpy_len` (only `_p` tested), `strcasecmpeq`, `unescapecpy_p`
- builder.h: `append_len_unsafe_p`, `pushbackn_len_unsafe_p`, `pushfrontn_len_unsafe_p`
- macros: `jstr_at` (broken under DEBUG!), `jstr_foreach`, `jstr_foreachi`
  (reportedly invalid C — verify it even compiles), `jstr_index`, `jstr_start`, `jstr_end`

Test smells worth bundling into fixes:

- ~~`T_S1` helper returned `.s2` → memcmp drivers compared s2 against s2.~~ **FIXED**: the differential drivers now read `.s1` directly (no accessor macros).
- `repro-replace-color.c` has crash-only assertions; fold into test-regex-replace.c.
- Stale `.bak` files in tests/ (test-string-extra3, test-io-extra3,
  test-replace-error) — delete.
- `tests/repro_crash.c` (underscore) is excluded by coverage's `repro-*.c`
  glob (`scripts/coverage:75`) — rename or widen glob.

### Highest-value new tests (ROI order)

| # | Test | Closes |
|:--|:--|:--|
| T1 | Failing test for B1: needle lens 0–3 through strstr_comp/exec/count vs libc | B1 / opt 1a |
| T2 | Fuzz binary mode enabled + oracle comparison for `_mem*` family over NUL-containing buffers | contract gap |
| T3 | `test-alloc-fail.c`: malloc-failure injection (`-Wl,--wrap=malloc`) asserting error returns + no corruption for reserve/rplc/re/itoa families | ~65 error lines, AGENTS.md priority #2 |
| T4 | Fork-based JSTR_PANIC=1 errdie exit-code test; JSTR_DEBUG=1 variant incl. `jstr_at` bounds check | B3, PANIC gap |
| T5 | `rplc(".*", "hello")` on `""` must yield `"hello"` | R3, retires root TODO |
| T6 | Backref edge cases: trailing `\` replacement, `\digit` ≥ nmatch, `\10` documented behavior | R1, R2, R5 |
| T7 | `test-revcpy-push.c`: revcpy_len, pushback/frontn_len_unsafe with n=0/1/many + sz bookkeeping | untested primitives |
| T8 | comp/exec contract sweep: needle lens 0…72 through memmem_comp→set→exec vs memmem/libc | guards future 7a work |
| T9 | io fd edges: readfilefd/freadfilefp with wrong file_size, unseekable fds, EINTR, writev partial-write | I1, I6 |
| T10 | `test-rmnchr.c`: rmnchr family n=0/n>occurrences/absent + sz updates | untested family core |

---

## 4. Build system & tooling

### Silent-failure modes (correctness of the build itself)

| # | Issue | Location |
|:--|:--|:--|
| S1 | Background jobs defeat failure detection: header-gen runs `update … &` then bare `wait` (always succeeds); object compilation likewise; link proceeds if even ONE `.o` built. Use the proven `xargs -P … || ret=$?` pattern from scripts/coverage. | `scripts/compile:55-89` |
| S2 | `scripts/test` pipeline exits with tee's status → failures don't set exit code; PASS counts grep all output. Add pipefail/check. | `scripts/test:62-64` |
| S3 | Setup steps mutate tracked source headers: check-page-size does `mv .bak` with no restore trap; check-undefined-macros truncates target before python runs. A crash leaves include/macros.h deleted/empty. | `scripts/check-page-size:8-10`, `check-undefined-macros:8-16` |
| S4 | check-scoped-macros exits 0 when its python checker crashes (empty stdout satisfies grep -v). | `scripts/check-scoped-macros:5` |
| S5 | Codegen silently drops functions: blank-line-in-body splits blocks and matching just skips (the AGENTS.md rule has NO lint enforcing it); unannotated blocks vanish in wrap_func_decls.py. Add a setup lint + warn on unmatched annotated blocks. | `scripts-py/jlib.py:162-207`, `wrap_func_decls.py:70-74` |
| S6 | Namespace-macro renaming misses overlapping occurrences separated by 1 char (experimentally reproduced: `FOO(FOO)` renames only first). Parity check locks the quirk in rather than catching it. | `scripts-py/jlib.py:59-63` |
| S7 | install script creates a symlink NAMED `/usr/lib` pointing at the .so (args reversed) and tests `-s` on a directory. Latently destructive — fix before anyone runs it on a fresh box. | `scripts/install:20-21` |
| S8 | bench/bench references `$tmp` before set; deterministic tmpdir fails after interrupted run; cc failures ignored → stale binaries benchmarked. | `bench/bench:7,15,18` |
| S9 | Implementation-header exclusion list (substring grep) duplicated in 3 scripts — dedupe into one shared list. | `scripts/compile:66`, `coverage:48`, `compile-nosimd:35` |
| S10 | test1 staleness check ignores regenerated headers/library; caching comment in test is dead anyway (tmpdir wiped by trap). | `scripts/test1:27`, `test:40,66-67` |

### Repo hygiene

- Stray applied-format-patch files in repo root (`0001-bench-add.patch`,
  `0002-bench-add.patch`, `0001-fix-memrcspn-….patch`) — safe to delete.
- `.gitignore`: add `build-nosimd/`, `scripts/get-page-size`; narrow overly
  broad `t` and `*coverage*` patterns.
- Untracked files that should be committed: BENCHMARKS.md, OPTIMIZATIONS.md,
  OPTIMIZATION_EXPLANATIONS.md, BUGS.md, BUGS-FIX.md, TEST-FIX.md, TODO,
  TODO.md, scripts/check-py-parity, scripts/compile-nosimd. Risk of loss.
- Junk: `scripts/coverage_tmp`, `scripts-py/__pycache__/`.
- Legacy `.pl` engine now referenced ONLY by check-py-parity — keep as
  regression harness for now; consider retiring once parity confidence is high.
- Malformed shellcheck directives `#shellcheck disable=disable=SC2086` in
  `scripts/test:2` and `bench/bench:2`.

---

## 5. Documentation drift (one batch commit)

| Doc | Problem |
|:--|:--|
| README.md:31 | Says `./build && sudo ./install` — **no ./build exists**; should be `./compile`. Scripts table (:114-123) omits compile/bench, lists fmt at wrong path. |
| AGENTS.md | References `./test-check-fail` 6× — **script does not exist anywhere**. Either add it (~10-line filter around scripts/test) or update refs; prescribed TDD workflow depends on it. `./bench` is a directory, runnable is `bench/bench`; same for `./see`. "4 variants" claim wrong (only 2 run). |
| OPTIMIZATIONS.md | §11c still open though parallel coverage landed; row 3d says "95%" vs BENCHMARKS.md "2.0x"; stale line refs (§5d builder.h 376→358); 5f fix already landed in 9f960d41 — mark done. |
| BUGS.md | Describes NORMALIZE_SZ helper that no longer exists (regex rewrite removed it). Run ASan suite against current regex.h; either close entries into BUGS-FIX.md with evidence or fix forward. |
| TODO.md / TODO(root) | Re-locate shifted anchors; root TODO is the R3 regex bug — fix + retire. TODO.md's PANIC=1 build variant item: implement in scripts/compile or close. |
| BENCHMARKS.md | countchr results exist inside bench-strchr.c but aren't reported — add rows or split bench-countchr.c. |

---

## 6. API inconsistencies & missing features

### Consistency fixes

- **Return-type annotation mismatches**: value-returning fns tagged
  `JSTR_FUNC_VOID` (suppresses warn_unused_result/returns_nonnull):
  `stpcpy_len` (stdstring.h:417, also wrong write_only range — writes n+1),
  `mempset`, `stpset`, `pushfront_unsafe_p`, `popback_p/popfront_p`,
  `toupperstr_p/tolowerstr_p` (ctype.h:18/32).
- **itoa base validation**: `base < 2 || > 36` never checked anywhere →
  div-by-zero UB (base 0) or infinite-loop overflow (base 1) *through the SAFE
  wrappers*. One guard fixes all. No uppercase-hex option exists.
  (`itoa.h:68-96, 144-185`)
- **Two atoi conventions**: `atoi` family auto-detects base/skips whitespace
  via strtol (stdstring.h:501-508) while `atoi_len` is a raw decimal parser
  with no '+'/overflow detection (itoa.h:316-367) — undocumented divergence;
  `-5` fed to `atou_len` wraps silently.
- **Naming**: `assignnchr` takes a length but lacks `_len` suffix
  (builder.h:365-378); `strcasecmp_len` (ordering) vs `strcasecmpeq_len`
  (equality) near-collision, and strcasecmp_len's doc ("N must be lower than
  the length") is false — it delegates to strncasecmp which stops at NULs
  (stdstring.h:83-87).
- **comp/exec asymmetry**: strstr/casestr store shift state in the field exec
  re-interprets as needle length; works today only via fallback accidents +
  a `#error` assert (string.h:804-806, 831-874). Fragile contract.
- **Three "not-equal" encodings** across cmpeq variants (A1, string.h:278-281,
  stdstring.h:164-239).

### Missing features (vs sds/bstrlib/stb_ds demand)

1. `split`/`join` producing arrays into builders (most-requested primitive class).
2. Minimal UTF-8: `utf8_valid`, `utf8_strlen`, decode-next, substr-by-rune.
3. Builder: indexed `insert(idx)`/`erase(idx,len)`, `jstr_cmp` ordering
   compare + hash (map-key use), view/slice type, public va_list entry
   (`vasprintf_j` — asprintf_j takes `...` only, builder.h:926).
4. Search: `strlcpy`/`strlcat` adapters, `memcasecmp` ordering variant,
   `endsnul`/`endscasenul`, `memrmemnul`.
5. Numbers: `ftoa`/`atof_len`, zero-pad/width options, uppercase hex.
6. io: streaming reader (line/chunk iterator), atomic writefile (tmp+rename+
   fsync), `~user` expansion beyond `$HOME`, fnmatch-based traversal filter.

---

## 7. Code health (cosmetic / low)

- macros.h:1533-1550: JSTR_HAVE_PREAD/PWRITE guard triplicated verbatim.
- macros.h:738 vs 818: JSTR_ATTR_DEPRECATED arity differs between branches.
- simd.h:148,150: two `JSTR_HAVENT_*_SIMD` defines referenced nowhere (dead);
  STRCHRUL typo (should be STRCHRNUL).
- ctype.h:153: `#undef` of a macro never defined in the file.
- builder.h:154,191,1033,1086,1129 and io.h:344: `(void)x;` AFTER `return` —
  unreachable, intent was warning suppression.
- struct.h:35-38: `jstr_literal_ty.size` is `unsigned int` while
  `jstr_literal()` yields size_t; struct unused by core paths.
- ~230-line `jstr_vsprintf_maxlen` refactor candidate; six near-clone
  asprintf wrappers could be macro-generated like itoa.h's DEFINE pattern.
- Duplicated logic: trimstart/trimstart_p; grouping implemented twice with
  different algorithms (thousep_len_p vs thousepcpy_len_p, string.h:1616-1709).

---

## 8. Recommended action plan

**Wave 1 — correctness (each: failing test first)**
1. B1/1a else-if chain (+ T1) — trivial diff, fixes UB + jstr_count corruption.
2. R3 empty-haystack regex special-case (+ T5) — retires root TODO.
3. R1/R2 backref bounds checks (+ T6).
4. B2 countudigits rewrite + itoa base validation + B6 unsigned negate (+ itoa fuzz cases).
5. B3 jstr_at macro parens (+ first-ever JSTR_DEBUG=1 build variant, T4).
6. B4 assignnchr truncate+NUL.
7. I1 readstdin short-read loop + EINTR retries; I8 tilde termination.

**Wave 2 — perf (benchmark before AND after, update BENCHMARKS.md/OPTIMIZATIONS.md)**
1. 6b insertafterallchr two-pass single-alloc (measured ~900x headroom).
2. Fix B7, then wire SIMD dispatch for 3a/3b/2/3c (biggest untapped win per BENCHMARKS.md).
3. 5a-5e quick strlen wins (five small diffs).
4. 9c overflow builtins alongside Wave-1 size-math hardening.

**Wave 3 — infrastructure**
1. Create `./test-check-fail` (or fix AGENTS.md); fix scripts' silent-failure modes (S1-S4); add blank-line lint (S5).
2. Fix scripts/install symlink bug (S7); delete stray patches/junk; commit untracked docs; .gitignore additions.
3. README/AGENTS/doc-drift batch commit (§5).
4. Enable binary fuzz mode (T2) + alloc-fail harness (T3) — closes the suite's two structural blind spots.

**Wave 4 — features/API** (§6) — pick by user demand; nothing here is load-bearing.
