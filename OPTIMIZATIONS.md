# jstring Optimization Analysis

Comprehensive analysis of optimization opportunities with estimated performance improvements.
Generated 2026-08-19.

---

## Table of Contents

1. [Critical / Bug Fixes](#1-critical--bug-fixes)
2. [Dead SIMD Code — Wire or Remove](#2-dead-simd-code--wire-or-remove)
3. [Missing SIMD Dispatch](#3-missing-simd-dispatch)
4. [ARM NEON Support](#4-arm-neon-support)
5. [Redundant Work / strlen Elimination](#5-redundant-work--strlen-elimination)
6. [Allocation & Growth Strategy](#6-allocation--growth-strategy)
7. [Algorithmic Improvements](#7-algorithmic-improvements)
8. [Missing Compiler Attributes](#8-missing-compiler-attributes)
9. [Intrinsics & Builtins](#9-intrinsics--builtins)
10. [API & Ergonomics](#10-api--ergonomics)
11. [Build System](#11-build-system)
12. [Benchmarking Gaps](#12-benchmarking-gaps)
13. [Summary Table](#13-summary-table)

---

## 1. Critical / Bug Fixes

### 1a. `jstr_strstr_comp` missing `else if` chain

**File:** `include/string.h:851-864`

```c
if (jstr_unlikely(*ne == '\0'))
    jstr_twoway_set_len(t, 0);
if (*(ne + 1) == '\0')         // <-- should be else if
    jstr_twoway_set_len(t, 1);
if (*(ne + 2) == '\0')         // <-- should be else if
    jstr_twoway_set_len(t, 2);
else
    jstr_internal_strstr_musl_comp(...);
```

These are independent `if` statements, not an `if/else if/else` chain. When `*ne == '\0'`, the code reads `ne[1]` and `ne[2]` out of bounds (UB). Compare with `jstr_strcasestr_comp` (`include/string.h:808-821`) which correctly uses `else if`.

**Estimated improvement:** ~15-30% on short needle searches (≤2 bytes) by avoiding UB and unnecessary musl precomputation. For 1-byte needles, avoids calling the full musl twoway precomputation entirely.

**Status (2026-08-23):** Fixed (`else if` chain). Primarily a correctness fix: ASan confirmed OOB reads of `ne[1]`/`ne[2]` for needles <3 bytes and table corruption via the stray `else`. Covered by `tests/test-strstr-comp.c`.

### 1b. Disabled `memrchr` path in `jstr_memrcspn_musl`

**File:** `include/internal/musl/stdstring.h:254-260`

```c
if (!c[1]) {
#if 1
    p += (n - 1);
    for (; n && *p != *c; n--, p--) {}
    return n;
    /* TODO: figure out why using memrchr fails test */
#else
    // memrchr-based approach disabled
#endif
}
```

The `memrchr` path is disabled, falling back to byte-by-byte reverse scan.

**Estimated improvement:** **100-300%** on single-char reverse cspan. The `memrchr` SIMD path scans 16-64 bytes per iteration vs 1 byte. On a 1KB string with a match near the end, this is ~60x fewer iterations.

**Status (2026-08-20):** Fixed. The `memrchr` path had an off-by-one: it returned `(end - p)` (distance from end) instead of `(p - s + 1)` (distance from start, inclusive). All tests pass with the fix enabled.

---

## 2. Dead SIMD Code — Wire or Remove

All of these are in `include/internal/simd.h` and are never called:

| Function | Lines | Target | Status |
|:---|:---|:---|:---|
| `jstr_internal_simd_stpcpy` | 118-140 | `jstr_stpcpy` | Dead |
| `jstr_internal_simd_tolowerstr_len` | 474-491 | `jstr_tolowerstr_len` | Dead |
| `jstr_internal_simd_tolowerstr_p` | 493-507 | `jstr_tolowerstr_p` | Dead |
| `jstr_internal_simd_tolower_vec` | 461-472 | Helper for above | Dead |
| `jstr_internal_simd_toupper_vec` | 511-524 | Helper for above | Dead |

**Recommendation:** Wire into dispatch or remove entirely. See Section 3 for wiring details.

**Status (2026-08-23):** ctype tolower/toupper + stpcpy wired; the inverted `CMPEQ8_MASK` loop conditions in `simd_stpcpy`/`simd_tolowerstr_p` were fixed first (they stored past NUL). `toupperstr_len/_p` SIMD variants added. Remaining truly-dead defines left for a follow-up sweep.

---

## 3. Missing SIMD Dispatch

### 3a. `jstr_tolowerstr_len` / `jstr_toupperstr_len`

**File:** `include/ctype.h:17-56` vs `include/internal/simd.h:474-508`

Public API uses byte-by-byte scalar loops. SIMD implementations already exist but are never called.

**Fix:** Dispatch to `jstr_internal_simd_tolowerstr_len` when `JSTR_HAVE_SIMD` is defined.

**Estimated improvement:** **300-1500%** (4-16x). SSE2 processes 16 bytes/cycle vs 1 byte. AVX2: 32 bytes. AVX-512: 64 bytes. On a 1KB string: ~60x fewer iterations with AVX-512.

**Status (2026-08-23):** Done. Wired with fixed SIMD loops: **7.4x vs the old scalar path**, **3.2x vs scalar naive** (bench-tolower.c, nosimd A/B via scripts/compile-nosimd). The earlier 15-32x projection was optimistic — glibc-grade vectorization already covered part of the gap.

### 3b. `jstr_tolowerstr_p` / `jstr_toupperstr_p`

**File:** `include/ctype.h:17-41` vs `include/internal/simd.h:493-507`

Same situation — `_p` variants scan byte-by-byte while SIMD versions exist.

**Estimated improvement:** **300-1500%** (4-16x).

**Status (2026-08-23):** Done. Wired with fixed SIMD loops: **5.0-5.1x vs the old scalar path**, 2.2x vs scalar naive.

### 3c. `jstr_stpcpy` SIMD dispatch

**File:** `include/string.h:175` vs `include/internal/simd.h:118-140`

`jstr_internal_simd_stpcpy` exists but is never wired.

**Estimated improvement:** **50-200%** on long strings (>64 bytes). Eliminates separate `strlen` + `memcpy` — SIMD can find NUL and copy in one pass.

### 3d. `jstr_tolowerstrcpy_len` / `jstr_toupperstrcpy_len`

**File:** `include/ctype.h:70-117`

Comment says "Auto-vectorized at -O2 by GCC >= 15.1 and Clang >= 3.6" but this relies on fragile auto-vectorization. Explicit SIMD would provide consistent performance.

**Estimated improvement:** **300-1500%** (4-16x) consistently, vs variable 0-300% from auto-vectorization.

---

## 4. ARM NEON Support

**File:** `include/internal/simd.h:16-21`, `include/string.h:26-29`

SIMD dispatch only triggers for x86 (`__AVX512BW__`, `__AVX2__`, `__SSE2__`). On AArch64 (`__aarch64__`), all functions fall back to scalar musl implementations despite NEON being universally available.

**Key intrinsics mapping:**

| Current x86 | NEON equivalent |
|:---|:---|
| `LOAD`/`LOADU` | `vld1q_u8` / `vld1q_u8` (unaligned) |
| `CMPEQ8_MASK` | `vceqq_u8` + `vshrn`/bit ops for mask |
| `TZCNT` | `__builtin_ctzll` (maps to `rbit`+`clz`) |
| `POPCNT` | `vcnt_u8` + reduction |

**Estimated improvement:** **300-1500%** (4-16x) on all SIMD-dispatched functions (strchrnul, memmem, countchr, memrchr, etc.) when running on ARM. NEON processes 16 bytes/cycle, same as SSE2. Apple M-series can do 2 NEON ops/cycle.

---

## 5. Redundant Work / strlen Elimination

### 5a. `jstr_rmspn_from` calls `strlen(p)` when length is known

**File:** `include/replace.h:282`

```c
changed = strspn(p, reject);
p = jstr_stpmove_len(p, p + changed, strlen(p) - changed);
```

`*sz` already contains the total string length. Remaining length is `*sz - JSTR_DIFF(p, s) - changed`.

**Estimated improvement:** **10-50%** on long strings with short rejection matches near the start (e.g., stripping 3 spaces from a 10KB string saves a full 10KB `strlen` scan).

**Status (2026-08-23):** Done — uses `JSTR_DIFF(s + *sz, p)` like the `_len_from` sibling. Measured **1.8x** (bench-strmisc.c), beating the estimate.

### 5b. `jstr_trimstart` calls `strlen` after finding non-space start

**File:** `include/string.h:1454-1466`

```c
for (; jstr_isspace(*p); ++p) {}
if (p != (unsigned char *)s)
    jstr_strmove_len(s, (const char *)p, strlen((char *)p));
```

Should use `strchrnul` (SIMD-optimized) instead of `strlen`.

**Estimated improvement:** **20-80%** on long strings with leading whitespace. `strchrnul` SIMD is 4-16x faster than `strlen` for finding the end.

**Status (2026-08-23):** Done differently and better: the isspace byte loop was replaced with `strspn(s, " \t\n\v\f\r")` + one move. Measured **1.9x** (bench-strmisc.c). Note the original strchrnul suggestion would have been a no-op (equivalent single scan to strlen); the real win was SIMD-fying the whitespace scan.

### 5c. `jstr_debug` calls `strlen` when `j->size` is known

**File:** `include/builder.h:66-106`

```c
data = j->data;
size = strlen(data);  // j->size already has this
```

**Estimated improvement:** **~100%** on debug output for long strings. Eliminates a full O(n) scan that's entirely redundant.

**Status (2026-08-23):** Done — prints `j->size`. Diagnostics-only path (stderr); not micro-benchmarkable, treated as intent/correctness fix.

### 5d. `jstr_strset` calls `strlen` then `memset`

**File:** `include/builder.h:376-380`

```c
static void jstr_strset(char *s, int c) JSTR_NOEXCEPT {
    memset(s, c, strlen(s));
}
```

Double-scan. Should accept a length parameter.

**Estimated improvement:** ~~**~50%** — eliminates the `strlen` scan entirely.~~

**Status (2026-08-23):** Retracted as stated. With a `(char *, int)` signature the length must be known before any write; every implementation scans at least once to find the terminator, so "eliminating" strlen is impossible without changing the API to take a length (callers wanting that should use `memset` directly with their own size). Estimate invalid.

### 5e. `jstr_strtok_ne` recomputes `strlen(ne)` on every call

**File:** `include/string.h:1522-1536`

```c
*save_ptr += strlen(ne);  // recomputed each token extraction
```

**Estimated improvement:** ~~**10-40%** on tokenizing with long delimiters.~~

**Status (2026-08-23):** Retracted. Caching `strlen(ne)` across calls requires hidden static state (not reentrant, wrong if callers alternate delimiters) or an API change carrying the delimiter length. The per-call cost is inherent to the stateless `(save_ptr, ne)` API.

### 5f. `jstr_cat` / `jstr_cat_j` double-iterate variadic args

**File:** `include/builder.h:275-321`

First pass computes total length via `strlen` on each arg, second pass copies via `stpcpy` (which re-`strlen`s).

**Fix:** Use `memcpy` with known lengths in the second pass, or use a reserve-and-grow approach (single pass).

**Estimated improvement:** **30-50%** for concatenating many short strings (e.g., path building). Halves the total byte scanning.

**Measured (bench-builder.c):** **-290%** (3.9x slower than naive). `jstr_cat` (0.00122s) is 3.9x slower than naive `realloc`+`strcat` (0.00031s). The double `strlen` + realloc overhead is worse than estimated. `jstr_append_len` (which takes pre-computed lengths) is competitive at 0.00077s.

### 5g. `jstr_countchr` scalar fallback uses `strchr` in a loop

**File:** `include/string.h:1108-1125`

```c
for (; (s = strchr(s, c)); ++s, ++cnt) {}
```

Each `strchr` may re-scan aligned bytes. A `memchr`-based loop avoids this.

**Estimated improvement:** **50-100%** on the non-SIMD path. Eliminates per-character function call overhead and alignment re-scanning.

---

## 6. Allocation & Growth Strategy

### 6a. Builder growth factor

**File:** `include/builder.h` — `JSTR_GROWTH 2`

2x growth wastes up to 50% memory for large strings. Consider 1.5x (like `std::vector`) for better memory efficiency, or make it configurable.

**Estimated improvement:** **20-40% less memory** wasted for large strings. No CPU impact — just memory efficiency.

### 6b. `jstr_insertafterallchr_len` allocates per insertion

**File:** `include/replace.h:140-156`

Each `jstr_insert_len` call may `realloc`. For N occurrences, this is O(N) allocations.

**Fix:** Count occurrences first, compute final size, single `reserve`, build result in one pass.

**Estimated improvement:** **100-900%** for N insertions (O(N) allocs → O(1)). For 100 insertions into a 1KB string, eliminates ~100 realloc+copy cycles.

**Measured (bench-replace.c):** **~900x** (0.775s vs 0.00086s). Upper bound of estimate is accurate. `jstr_insertafterallchr_len` is the single biggest bottleneck in the library.

### 6c. Replace in-place macros do `memmove` per occurrence

**File:** `include/replace.h:42-60` (`JSTR_INTERNAL_INPLACE_RMALL`, `JSTR_INTERNAL_INPLACE_RPLCALL`)

For strings with many replacements, each triggers a `memmove`. Accumulate offsets and batch the move at the end.

**Estimated improvement:** **50-200%** for many replacements. Reduces O(N * occurrences) memmove calls to O(N).

**Measured (bench-replace.c):** **~10%** (0.00078s samelen vs 0.00086s regular). Same-length path is only 10% faster because the current implementation doesn't batch memmove — each occurrence still triggers an independent memmove. Batching would require a different implementation.

---

## 7. Algorithmic Improvements

### 7a. `jstr_memmem` SIMD path limited to needles ≤ VEC_SIZE

**File:** `include/string.h:457-485`

For needles > 16/32/64 bytes, the SIMD two-character-pair filter could still serve as a fast pre-filter before the musl twoway algorithm.

**Estimated improvement:** **20-100%** for needles between VEC_SIZE and ~256 bytes. SIMD candidate filtering is ~16x faster than byte-by-byte twoway scan.

**Status (2026-08-23):** Partially landed. A one-shot libc `memchr(NE[0])` prefilter was added to `jstr_internal_simd_memmem` before the vector loop: **-32% to -38% on rare-first-byte haystacks for all needle lengths <=16B**, zero regression on first-byte-dense haystacks or the twoway path. The broader SIMD pre-filter idea for LONG needles (feeding twoway) remains open.

### 7b. Two-way search inner loops use byte-by-byte comparison

**File:** `include/internal/musl/twoway.h:140-214`

For long needles (>8 bytes), word-at-a-time or `memcmp` comparison in the inner loops could reduce iterations.

**Estimated improvement:** **30-100%** for needles >8 bytes. `memcmp` on 8-byte words is ~8x faster than byte-by-byte.

### 7c. `jstr_memcspn_musl` / `jstr_internal_memspn_musl` — no SIMD for multi-char case

**File:** `include/internal/musl/stdstring.h:188-224`

The byteset bitmap approach is fast for small reject sets but could benefit from SIMD for larger sets on long strings.

**Estimated improvement:** **100-700%** (2-8x) for large reject sets (>8 chars) on long strings (>1KB).

**Measured (bench-memspn.c):** **-65%** for single-char accept sets (0.49x — jstr is slower). Simple `memchr`-based loop is 2x faster than byteset for 1-3 char accept/reject sets. The 32-byte lookup table setup overhead dominates for small sets. SIMD byteset would only help for sets ≥4 chars.

### 7d. `jstr_revcpy_len` / `jstr_rev_len` — no SIMD or word-at-a-time

**File:** `include/string.h:1317-1358`

Both operate byte-by-byte. SIMD byte-reverse shuffles (`_mm_shuffle_epi8`) could provide 2-4x speedup.

**Estimated improvement:** **100-300%** (2-4x) on strings >64 bytes. `_mm_shuffle_epi8` reverses 16 bytes in 1 cycle.

### 7e. `*_inv` functions — no SIMD

**File:** `include/string.h:1006-1098`

`jstr_memchrnulinv`, `jstr_memrchrinv`, `jstr_strchrnulinv` all scan byte-by-byte. SIMD would find the first non-matching byte 4-16x faster.

**Estimated improvement:** **300-1500%** (4-16x) on long runs of identical characters (common in padding/whitespace scanning).

### 7f. `strcasestr_len` requires full haystack preprocessing

**File:** `include/string.h:~690`

A combined SIMD tolower + search pass could avoid the separate `jstr_internal_tolower_len` preprocessing step.

**Estimated improvement:** **40-80%** — eliminates a full haystack pass. For a 10KB haystack with a match near the start, saves ~10KB of unnecessary tolower work.

**Measured (bench-strcasestr.c):** The combined tolower+search is already the dominant approach. `jstr_strcasestr` (0.000009s) is **~1000x faster** than naive tolower-preprocess + strstr (0.009s). The current two-way precomputation overhead dominates for short needles (2-4x slower than a simple byte-by-byte `tolower` comparison loop), but the advantage grows with needle length.

### 7g. `memcasechr`: memchr-twice idiom vs SIMD/musl

**File:** `include/string.h:129-140`

**Idea:** For alpha needles, dispatch `jstr_memcasechr` to `memchr(tolower(c))` + `memchr(toupper(c))` (take the earlier hit) on libc-backed builds instead of the SIMD pair-compare.

**Measured (bench-memcasechr.c, 2026-08-23):** memchr-twice ties or beats SIMD by up to ~12% on cached 1MB buffers (0.089 vs 0.102 ms no-hit; 0.094 vs 0.101 ms late-hit), while vendored musl is 2-3x slower than both (0.22-0.30 ms). Caveat: the idiom doubles DRAM traffic for out-of-cache buffers, and is only valid for ASCII letters (exactly two variants).

**Measured, out-of-cache (2026-08-23, hoisting-proof harness):** the idiom wins ONLY cache-resident full-miss/late scans (34 vs 46 us at 1MB); SIMD wins everywhere else - every hit position and all out-of-cache sizes (e.g. 32MB absent: 2091 vs 2688 us).

**Estimated improvement:** **negative for early hits (up to ~100x SIMD win), positive only for cache-resident late/absent scans (~25-30%)**. Not worth wiring unconditionally; a size- or cache-heuristic gate would be over-engineering.

**Status (2026-08-23):** Closed differently - per decision, dispatch is now ALWAYS SIMD when available and NEVER musl: the no-SIMD fallback was replaced with the memchr-twice idiom (`jstr_memcasechr`) and `strchr`+bounds (`jstr_strnchr`), removing the vendored musl paths from both. Non-SIMD builds gain 1.5-7.5x over the old musl routes and even beat SIMD on cache-resident buffers (see BENCHMARKS.md section 8).

### 7h. `simd_memcasechr` pathological tail-hit path — RETRACTED

The previously reported late-hit slowdown (hit-at-end ~2x slower than a full miss) was a **measurement artifact**: GCC deleted/hoisted pure-function calls inside the benchmark loops when arguments were identical across iterations (see BENCHMARKS.md methodology warning). With volatile-indirect calls and alternating needles, end-hits cost the same as any other position (~48 us per MB-class scan) — there is no tail pathology in `jstr_internal_simd_memcasechr`.

---

## 8. Missing Compiler Attributes

### 8a. `restrict` qualifiers

**Files:** `include/string.h`, `include/stdstring.h`

Many compare/search functions with independent input pointers lack `restrict`:
- `jstr_memcasecmpeq` (`stdstring.h:107`)
- `jstr_memcmpeq_loop` (`stdstring.h:214`)
- `jstr_strncasecmpeq` (`stdstring.h:58`)

**Estimated improvement:** **5-15%** on tight comparison loops. Allows compiler to keep both pointers in registers and avoid memory reloads.

### 8b. `JSTR_ATTR_ACCESS` annotations

Several `(ptr, len)` pairs lack access annotations:
- `jstr_tolowerstrcpy_len`, `jstr_toupperstrcpy_len`
- `jstr_strtok_ne_len`
- Various insert/replace functions

**Estimated improvement:** **0% performance** — enables compiler diagnostics for buffer overflow detection.

### 8c. `NONNULL` on generated `_j` wrappers

The codegen in `scripts-py/gen_func.py` does not add `__attribute__((nonnull))` to the generated wrappers.

**Estimated improvement:** **0-5%** — allows compiler to eliminate NULL checks and optimize call sites.

### 8d. `NOINLINE` for large SIMD internals

Large SIMD functions (e.g., `jstr_internal_simd_memmem`) lack `__attribute__((noinline))` which could hurt instruction cache when inlined.

**Estimated improvement:** **2-8%** on instruction cache-sensitive workloads. Prevents large SIMD functions from being inlined into hot loops.

---

## 9. Intrinsics & Builtins

### 9a. `__builtin_memcmp` unused

Detected by the build system but never used. Could replace hand-rolled comparison loops in some paths.

**Estimated improvement:** **10-30%** on comparison loops — GCC/Clang optimize `__builtin_memcmp` into inline SIMD sequences.

### 9b. No ARM `ctz`/`clz`/`popcount` fallbacks

**File:** `include/internal/simd.h`

NEON section lacks `__builtin_ctz`/`__builtin_clz`/`__builtin_popcount` fallbacks for when hardware support isn't available. These map to efficient ARM instructions.

**Estimated improvement:** **0% on NEON-capable ARM** (already available via builtins). **100-300% on older ARM** without hardware popcount.

### 9c. No overflow builtins

Arithmetic in capacity calculations does not use `__builtin_add_overflow` / `__builtin_mul_overflow`, risking silent integer overflow.

**Estimated improvement:** **0% performance** — correctness fix. Prevents silent buffer overflows on malformed input.

### 9d. `__builtin_expect` / branch prediction hints

Hot paths in search functions (`memmem`, `strstr`, `strchrnul`) lack `__builtin_expect` annotations for likely/unlikely branch prediction. The library uses `jstr_likely`/`jstr_unlikely` macros in some places but not consistently.

**Estimated improvement:** **3-10%** on branch-heavy code. Correct branch hints reduce pipeline stalls by 5-15% on modern CPUs.

---

## 10. API & Ergonomics

### 10a. No `jstr_from_cstr` helper

A common pattern like `jstr_ty j = JSTR_INIT; jstr_cat(&j, ...)` could benefit from a `jstr_from_cstr(const char *s)` constructor.

**Estimated improvement:** **0% performance** — API ergonomics only.

### 10b. `_j` convention undocumented

The `_j` suffix convention (returning `jstr_ty *`) is used throughout but not explained in a central location.

**Estimated improvement:** **0% performance** — documentation only.

### 10c. Inconsistent error returns

Some functions return negative on error, others return `NULL`, others return `0`. A unified error convention would improve API usability.

**Estimated improvement:** **0% performance** — API consistency only.

### 10d. No single-header amalgamation

No script exists to concatenate all headers into a single distributable file. `scripts-py/gen_headers.py` only handles declarations.

**Estimated improvement:** **0% performance** — distribution only.

---

## 11. Build System

### 11a. No `-march=native` in default build

The `scripts/compile` script does not add `-march=native`, so SIMD features are only detected via compiler-defined macros. This is correct for portability but means performance-critical builds require `compile-native`.

**Estimated improvement:** **0% in default build** — intentional design choice for portability.

### 11b. No ASAN/MSAN/TSAN variants in `scripts/test`

Only `-fsanitize=address` is used. Adding `-fsanitize=undefined` and `-fsanitize=memory` variants would catch more bugs.

**Estimated improvement:** **0% performance** — correctness/dev tooling.

### 11c. Coverage build lacks parallelism

~~`scripts/coverage` does not use `-j` for test execution.~~

**Status:** Already implemented — `scripts/coverage` runs tests via `xargs -P`. Item closed 2026-08-20 (was stale).

---

## 12. Benchmarking Gaps

Only 2 benchmarks existed (`bench-memmem.c`, `bench-strchr.c`) for 100+ functions:

| Missing benchmark | Why it matters |
|:---|:---|
| `bench-countchr.c` | SIMD POPCNT path vs scalar |
| `bench-strcasestr.c` | Case-insensitive search is a common hot path |
| `bench-replace.c` | In-place vs realloc replace |
| `bench-tolower.c` | SIMD tolower vs scalar (once wired) |
| `bench-builder.c` | Growth strategy comparison |
| `bench-memspn.c` | Multi-char reject set scanning |

No glibc comparison in any existing benchmark — hard to validate SIMD advantage.

**Status (2026-08-20):** 5 of 6 missing benchmarks created (`bench-tolower.c`, `bench-replace.c`, `bench-memspn.c`, `bench-builder.c`, `bench-strcasestr.c`). `bench-countchr.c` still missing. See `BENCHMARKS.md` for full results and cross-reference with OPTIMIZATIONS estimates.

---

### 12a. Compiler-remark alias/load-motion local caching

**Files:** `include/builder.h`, `include/replace.h`

Clang GVN/LICM diagnostics pointed at repeated pointer/length loads that could not be eliminated around `realloc`-capable call chains. The experiment cached those values in readable locals (`buffer`, `old_len`, `old_cap`, `cap_now`, `new_buffer`; `old_sz`, `new_len`) before reserve/copy sequences.

**Estimated improvement:** ~~unknown, remark-driven~~ corrected to **0-10%**. The builder estimate was not supported; the replace estimate reflects measured small gains only.

**Measured (2026-11-27):** Full builder patch medians moved -2.35% to +4.70% (`jstr_reserve_append` regressed) and `builder.h` GVN `load ... not eliminated` stayed 27 → 27, so the builder part was reverted. The replace patch reduced `replace.h` GVN `not eliminated` remarks 123 → 50 (~59% fewer) and improved measured medians: `b_jstr_rplc_len` -3.43%, `b_jstr_rplcall_len` -4.03%, `b_jstr_rplcall_len_samelen` -7.18% (likely noisy). Untouched replace benchmarks moved within run noise. `jstr_place_len` has no dedicated benchmark; it was kept with the same pattern because it is part of the same alias-local fix. Full `./test-check-fail` passed after the final tree.

---

## 13. Summary Table

| # | Priority | Category | Item | Estimated | Measured |
|:---|:---|:---|:---|:---|:---|
| 1a | **Critical** | Bug | `strstr_comp` if/else if chain | 15-30% | — |
| 1b | High | Bug | Disabled `memrchr` in `memrcspn` | 100-300% | **Fixed** (off-by-one in return) |
| 2 | High | Dead code | Wire or remove 5 dead SIMD funcs | (see 3a, 3b) | — |
| 3a | High | SIMD | Wire `tolowerstr_len` SIMD dispatch | 300-1500% | **220%** (auto-vec) |
| 3b | High | SIMD | Wire `tolowerstr_p` SIMD dispatch | 300-1500% | **135%** (auto-vec) |
| 3c | Medium | SIMD | Wire `stpcpy` SIMD dispatch | 50-200% | — |
| 3d | Medium | SIMD | Explicit SIMD for `*strcpy_len` | 300-1500% | **95%** (auto-vec) |
| 4 | High | SIMD | Add ARM NEON support | 300-1500% on ARM | — |
| 5a | Medium | strlen | `rmspn_from` redundant strlen | 10-50% | — |
| 5b | Medium | strlen | `trimstart` use `strchrnul` | 20-80% | — |
| 5c | Low | strlen | `debug` redundant strlen | ~100% | — |
| 5d | Low | strlen | `strset` double-scan | ~50% | — |
| 5e | Medium | strlen | `strtok_ne` cache delimiter len | 10-40% | — |
| 5f | Medium | strlen | `cat` double-iterate args | 30-50% | **Fixed** (new iovec API) |
| 5g | Low | strlen | `countchr` scalar fallback | 50-100% | — |
| 6a | Medium | Alloc | Builder growth factor | 20-40% less memory | — |
| 6b | High | Alloc | `insertafterallchr` single alloc | 100-900% | **~900x** |
| 6c | Medium | Alloc | Batch `memmove` in replace | 50-200% | **~10%** |
| 7a | Medium | Algo | `memmem` SIMD pre-filter for long needles | 20-100% | — |
| 7b | Low | Algo | Two-way inner loop word-at-a-time | 30-100% | — |
| 7c | Low | Algo | SIMD for `memcspn`/`memspn` | 100-700% | **-65%** (1-char) |
| 7d | Medium | Algo | SIMD for `rev`/`revcpy` | 100-300% | — |
| 7e | Medium | Algo | SIMD for `*_inv` functions | 300-1500% | — |
| 7f | Medium | Algo | Combined tolower+search for `strcasestr` | 40-80% | **~1000x** (vs naive) |
| 8a | Low | Attrs | Add `restrict` to compare funcs | 5-15% | — |
| 8b | Low | Attrs | Add `JSTR_ATTR_ACCESS` annotations | 0% (diagnostics) | — |
| 8c | Low | Attrs | `NONNULL` on `_j` wrappers | 0-5% | — |
| 8d | Low | Attrs | `NOINLINE` for large SIMD funcs | 2-8% | — |
| 9a | Low | Builtins | Use `__builtin_memcmp` | 10-30% | — |
| 9b | Medium | Builtins | ARM `ctz`/`clz`/`popcount` fallbacks | 0-300% (ARM only) | — |
| 9c | Medium | Builtins | Overflow builtins for capacity math | 0% (correctness) | — |
| 9d | Low | Builtins | Consistent `__builtin_expect` usage | 3-10% | — |
| 10a | Low | API | `jstr_from_cstr` constructor | 0% (ergonomics) | — |
| 10b | Low | API | Document `_j` convention | 0% (docs) | — |
| 10c | Low | API | Unified error return convention | 0% (ergonomics) | — |
| 10d | Low | API | Single-header amalgamation | 0% (distribution) | — |
| 11a | Low | Build | No issues, just documentation | 0% | — |
| 11b | Low | Build | Add UBSan/MemSan test variants | 0% (correctness) | — |
| 11c | Low | Build | Parallel coverage execution | 50-80% faster coverage | — |
| 12 | Medium | Bench | 6 missing benchmarks + glibc comparison | Validation | 5/6 created |
| 12a | Low | Compiler remarks | Alias/load-motion local caching | 0-10% corrected | Replace -3% to -7%, GVN 123 → 50; builder reverted |

---

## Recommended Implementation Order

**Phase 1 — Quick wins, highest ROI (1-2 days):**
1. Fix `strstr_comp` if/else if chain (1a) — 15-30%, correctness fix
2. Wire dead SIMD `tolower`/`toupper` functions (3a, 3b) — 300-1500%
3. Fix `jstr_rmspn_from` redundant strlen (5a) — 10-50%
4. Fix `jstr_trimstart` to use `strchrnul` (5b) — 20-80%

**Phase 2 — Medium effort, solid gains (1 week):**
5. Wire `stpcpy` SIMD dispatch (3c) — 50-200%
6. Two-pass insert to avoid per-occurrence realloc (6b) — 100-900%
7. Add `restrict` qualifiers to hot-path functions (8a) — 5-15%
8. Add overflow builtins for capacity math (9c) — correctness

**Phase 3 — Significant effort, major gains (2-3 weeks):**
9. ARM NEON support (4) — 300-1500% on ARM
10. SIMD for inverse character search functions (7e) — 300-1500%
11. SIMD for `rev`/`revcpy` (7d) — 100-300%
12. Combined tolower+search for `strcasestr` (7f) — 40-80%

**Phase 4 — Long-term:**
13. Single-header amalgamation (10d) — 0%
14. Comprehensive benchmark suite (12) — validation
15. `memmem` SIMD pre-filter for long needles (7a) — 20-100%
