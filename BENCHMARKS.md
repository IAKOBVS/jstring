# jstring Benchmark Results

Raw benchmark data from the suite in `bench/`. All times in seconds, lower is better.
Compiled with `-march=native -O2 -std=c99`, linked against `build/lib/libjstr.so`.

Generated 2026-08-23.

---

## Table of Contents

1. [tolower / toupper](#1-tolower--toupper)
2. [Replace](#2-replace)
3. [memspn / memcspn](#3-memspn--memcspn)
4. [Builder](#4-builder)
5. [strcasestr](#5-strcasestr)
6. [memmem / strstr / strrstr](#6-memmem--strstr-- strrstr)
7. [Cross-Reference with OPTIMIZATIONS.md](#7-cross-reference-with-optimizationsmd)
8. [Vendored musl vs normal dispatch vs SIMD vs scalar](#8-vendored-musl-vs-normal-dispatch-vs-simd-vs-scalar)
9. [Header generator: C parser vs Python](#9-header-generator-c-parser-vs-python)
10. [Compiler-remark alias/load-motion experiment](#10-compiler-remark-aliasload-motion-experiment)

---

## 1. tolower / toupper

Benchmarks: `bench-tolower.c`. **Updated 2026-08-23: the explicit SIMD dispatch is now wired** (OPT items 3a/3b/2), and the previously inverted `CMPEQ8_MASK` loop conditions in `simd_stpcpy`/`simd_tolowerstr_p`/`simd_toupperstr_*` are fixed. The no-SIMD baseline was measured with `scripts/compile-nosimd`.

| Function | SIMD wired (s) | Before wiring (nosimd build) | Scalar naive | vs before | vs naive |
|:---|---:|---:|---:|---:|---:|
| `jstr_tolowerstr_len` | 0.00726 | 0.05410 | 0.02326 (simple) | **7.4x** | **3.2x** |
| `jstr_toupperstr_len` | 0.00731 | 0.05324 | 0.02399 (simple) | **7.3x** | **3.3x** |
| `jstr_tolowerstr_p` | 0.01086 | 0.05430 | 0.02367 (simple) | **5.0x** | **2.2x** |
| `jstr_toupperstr_p` | 0.01062 | 0.05447 | 0.02334 (simple) | **5.1x** | **2.2x** |

**Observation:** Wiring the existing (previously dead) SSE2 dispatch delivers 5.0-7.4x over the old scalar path and 2.2-3.3x over hand-written scalar baselines, within the 300-1500% estimate of OPTIMIZATIONS.md §3a/3b. Note the old scalar jstr loops were themselves ~2.3x slower than the naive baseline (`jstr_tolower` table lookup overhead), which the SIMD path also eliminates.

## 1b. stpcpy

Benchmarks: `bench-stpcpy.c` (new). 500KB buffer, 200 iterations.

| Function | Time (s) | Notes |
|:---|---:|:---|
| `jstr_stpcpy` | 0.00520 | Routes to glibc `stpcpy` when available (`JSTR_HAVE_STPCPY`) |
| libc `stpcpy` | 0.00421 | — |
| `jstr_internal_simd_stpcpy` | not reachable on glibc | Engages only when libc lacks `stpcpy` (e.g., musl builds) |
| scalar loop | 0.03009 | Naive baseline |

**Observation:** On glibc, `jstr_stpcpy` correctly prioritizes libc's AVX2-optimized `stpcpy`; our SIMD fallback (now fixed for its inverted NUL-detection loop) only engages on libcs without `stpcpy`, where it beats a naive byte loop by ~6x on long strings (SIMD loop itself measured at parity with libc in isolation). OPT item 3c verdict: wiring done as a portability fallback; no gain possible over glibc asm by design.

#### Is simd/musl stpcpy faster than strlen+memcpy? (`bench-stpcpy2.c`, 500KB x300, best of 3)

| Implementation | long | short31 | vs libc |
|:---|---:|---:|---:|
| libc `stpcpy` (AVX2 asm) | 5.81 ms | 0.001 ms | 1.00x |
| **simd stpcpy** (replica of the fixed internal) | **6.75 ms** | 0.004 ms | 1.16x |
| `strlen` + `memcpy(n+1)` idiom | 7.11 ms | **0.001 ms** | 1.22x |
| musl-style byte loop | 60.9 ms | 0.004 ms | 10.5x |

Verdict:

- **Long strings:** single-pass stpcpy beats the two-call idiom, but only by ~5% for our SSE2 version (both are memory-bound; the idiom's extra read pass is small against the dominant write). glibc's own `stpcpy` stays fastest.
- **Short strings:** `strlen+memcpy` wins outright - two fast calls beat any loop with per-call alignment setup.
- **musl-style byte-loop stpcpy is not viable** for long strings (10.5x slower than libc).
- Practical rule unchanged: prefer `jstr_stpcpy`/libc `stpcpy`; keep `_len` variants when lengths are already known.

---

## 2. Replace

Benchmarks: `bench-replace.c`. **Updated 2026-08-23: `jstr_insertafterallchr_len` rewritten to the two-pass single-allocation algorithm** (count matches via `memchr`, one `reservealways`, backward rebuild via `memrchr`). Correctness pinned by `tests/test-replace-insertafterall.c`.

| Function | Time (s) | Notes |
|:---|---:|:---|
| `jstr_rplcall_len` | 0.00076 | Full replace-all |
| `jstr_rplcall_len_samelen` | 0.00074 | Replace-all, same length (no realloc) |
| `jstr_rplcallchr` | 0.00208 | Replace all occurrences of a char |
| `jstr_rplcchr_len` | 0.00002 | Single char insert |
| `jstr_rplc_len` | 0.00003 | Single insert |
| `jstr_count` | 0.00342 | Count occurrences |
| `jstr_insertafterallchr_len` | **0.00570** (was **0.72731**) | **127x faster** after the two-pass rewrite |

**Observation:** The per-occurrence `insert_len` + tail `memmove` bottleneck (O(n*k)) is eliminated: 0.727s → 0.0057s for 10 iterations over a 500KB buffer with ~250k matches. Sibling functions are unchanged within noise.

---

## 2b. rmspn / trimstart

Benchmarks: `bench-strmisc.c` (new). 500KB buffer, 200 iterations. Measured before/after the strlen-reduction fixes (OPT items 5a/5b).

| Function | Before (s) | After (s) | Speedup |
|:---|---:|---:|---:|
| `jstr_rmspn_from` (5a: drop redundant `strlen`) | 0.01239 | 0.00686 | **1.8x** |
| `jstr_trimstart` (5b: isspace loop + move → `strspn` + move) | 0.01083 | 0.00585 | **1.9x** |

**Observation:** Both quick wins beat their estimates (5a est. 10-50%, 5b est. 20-80%). For 5c (`jstr_debug` now uses `j->size` instead of `strlen(j->data)`): diagnostics-only code path printing to stderr, not meaningfully micro-benchmarkable — treated as a correctness/intent fix. Items 5d (`jstr_strset`) and 5e (`strtok_ne`) are **not fixable**: both require the length before doing any work and the API provides none (any "fix" just renames the scan); their OPTIMIZATIONS.md estimates have been retracted accordingly.

---

## 2c. Regex replace rebuild path

Benchmarks: `bench-regreplace.c` (new). 200KB buffer with a digit every 64 bytes, pattern `\([0-9]\)`, replacement `\1\1\1\1\1`, `nmatch = 2`, 20 iterations. "Before" is the same library with the caller-side prefix `memmove` reinserted in the backref rebuild loop; "after" is the current tree.

| Implementation | Time (s) |
|:---|---:|
| in-place backref replace, before (redundant prefix `memmove`) | 0.01791 / 0.01763 / 0.01756 |
| in-place backref replace, after (prefix moved once by commit) | 0.01739 / 0.01765 / 0.01746 |
| naive out-of-place baseline (`jstr_re_exec_len` + separate output buffer) | 0.01177 |

**Observation:** The redundant `memmove` removal shows no measurable gain (0-2%, within run-to-run noise): each iteration runs thousands of `regexec` calls, which dominate the prefix copy of ~63 bytes per match. The change is kept for correctness (the old pre-copy could overwrite backreference group bytes before they were read) and readability, not as a performance win; there was no OPTIMIZATIONS.md estimate for it. The naive out-of-place baseline is faster than the in-place API here because it does no capacity/offset bookkeeping per match and writes into a preallocated buffer; the in-place variant's benefit is memory reuse, not throughput on this workload.

## 3. memspn / memcspn

Benchmarks: `bench-memspn.c`

Functions benchmarked: `jstr_memspn`, `jstr_memcspn`, `jstr_strrspn_len`, `jstr_strrcspn_len` vs simple baselines. Two accept-set sizes: single char and 3 chars.

| Function | Time (s) | vs Baseline | Speedup |
|:---|---:|:---|---:|
| `jstr_memspn3` | 0.00000516 | `simple_memspn3` (0.00000332) | **0.64x** (slower) |
| `jstr_memcspn3` | 0.00000555 | `simple_memcspn3` (0.00000562) | **1.01x** (even) |
| `jstr_strrspn3` | 0.00000481 | `simple_memrspn3` (0.00000277) | **0.57x** (slower) |
| `jstr_strrcspn3` | 0.00000645 | `simple_memrcspn3` (0.00000604) | **0.94x** (even) |
| `jstr_memspn1` | 0.00000501 | `simple_memspn1` (0.00000245) | **0.49x** (slower) |
| `jstr_memcspn1` | 0.00000897 | `simple_memcspn1` (0.00000317) | **0.35x** (slower) |

**Observation:** For single-char accept/reject sets, the simple `memchr`-based loop is **2-3x faster** than jstr's byteset approach. The byteset has setup overhead (building the 32-byte lookup table) that dominates for small accept sets. For 3-char sets, performance is roughly even. This suggests the byteset approach pays off only for larger accept sets (4+ chars).

---

## 4. Builder

Benchmarks: `bench-builder.c`

Functions benchmarked: `jstr_cat`, `jstr_cat_j`, `jstr_append_len`, `jstr_insert_len`, `jstr_reserve_append` vs naive `realloc` + `memcpy`.

| Function | Time (s) | vs Baseline | Speedup |
|:---|---:|:---|---:|
| `jstr_cat` | 0.00122 | `simple_realloc_strcat` (0.00031) | **0.26x** (slower) |
| `jstr_cat_j` | 0.00118 | — | — |
| `jstr_append_len` | 0.00077 | — | — |
| `jstr_insert_len` | 0.00453 | — | — |
| `jstr_reserve_append` | 0.00071 | — | — |

**Observation:** `jstr_cat` is **3.9x slower** than naive `realloc` + `strcat`. This confirms OPTIMIZATIONS.md §5f (`cat` double-iterates args — 30-50% overhead). The double `strlen` in `jstr_cat` (once for dst, once for src) adds measurable overhead. `jstr_insert_len` at position 0 (memmove entire buffer) is ~15x slower than `jstr_append_len`.

---

## 5. strcasestr

Benchmarks: `bench-strcasestr.c`

Functions benchmarked: `jstr_strcasestr`, `jstr_strcasestr_len` vs naive linear scan and tolower-preprocess approach. Three needle positions: front, middle, back of haystack.

| Function | Time (s) | vs Naive | vs tolower-preprocess |
|:---|---:|:---|---:|
| `jstr_strcasestr` ("abc" at front) | 0.00000963 | 3.5x slower | 931x faster |
| `jstr_strcasestr` ("ABC" at front) | 0.00000981 | 4.0x slower | 1055x faster |
| `jstr_strcasestr` ("xyz" at back) | 0.00000971 | 2.3x slower | 927x faster |
| `jstr_strcasestr_len` ("abc" at front) | 0.00000915 | 3.0x slower | 980x faster |
| `jstr_strcasestr_len` ("ABC" at front) | 0.00000889 | 3.6x slower | 1165x faster |
| `jstr_strcasestr_len` ("xyz" at back) | 0.00000851 | 1.9x slower | 1058x faster |

**Observation:** jstr_strcasestr is **~1000x faster** than tolower-preprocess + strstr (the typical naive approach). However, it is **2-4x slower** than a simple `tolower`-per-byte naive loop for small needles. This is because jstr's two-way precomputation overhead dominates for short needles. The advantage grows with needle length (see memmem benchmarks where jstr_strcasestr_len handles long needles well).

---

## 6. memmem / strstr / strrstr

Benchmarks: `bench-memmem.c`

Needle lengths from 1 to 52. Key data points for `jstr_memmem` vs naive `memmem`:

| Needle | `simple_memmem` (s) | `jstr_memmem` (s) | Speedup |
|:---|---:|---:|---:|
| "a" (1) | 0.00000183 | 0.00000441 | **0.42x** (slower) |
| "ab" (2) | 0.00000200 | 0.00000474 | **0.42x** (slower) |
| "abc" (3) | 0.00000207 | 0.00000456 | **0.45x** (slower) |
| "efgha" (5) | 0.00000196 | 0.00000433 | **0.45x** (slower) |
| "efghabcd" (8) | 0.00000185 | 0.00000442 | **0.42x** (slower) |
| "abcdefghijklmnopqrstuvwxyz" (26) | 0.00000210 | 0.00000449 | **0.47x** (slower) |
| "azbycxdwevfugthsirjqkplomn" (26, scrambled) | 0.00000206 | 0.00000433 | **0.48x** (slower) |
| 52-char (doubled) | 0.00000195 | 0.00000505 | **0.39x** (slower) |

Key data for `jstr_strstr_len` vs naive `strstr`:

| Needle | `simple_strstr` (s) | `jstr_strstr_len` (s) | Speedup |
|:---|---:|---:|---:|
| "a" (1) | 0.00000200 | 0.00000985 | **0.20x** (slower) |
| "ab" (2) | 0.00106948 | 0.00000844 | **127x faster** |
| "abc" (3) | 0.00213568 | 0.00000835 | **256x faster** |
| "efgha" (5) | 0.00312977 | 0.00000826 | **379x faster** |
| "efghabcd" (8) | 0.00521372 | 0.00000798 | **653x faster** |
| "abcdefghijklmnopqrstuvwxyz" (26) | 0.02291923 | 0.00000805 | **2847x faster** |
| 52-char (doubled) | 0.04865260 | 0.00000920 | **5288x faster** |

Key data for `jstr_strcasestr_len` vs glibc `strcasestr`:

| Needle | `strcasestr` (s) | `jstr_strcasestr_len` (s) | Speedup |
|:---|---:|---:|---:|
| "a" (1) | 0.00034961 | 0.00001395 | **25x faster** |
| "ab" (2) | 0.00034605 | 0.00000840 | **41x faster** |
| "abc" (3) | 0.00053589 | 0.00000882 | **61x faster** |
| "efgha" (5) | 0.00084872 | 0.00000828 | **102x faster** |
| "efghabcd" (8) | 0.00272570 | 0.00000902 | **302x faster** |
| "abcdefghijklmnopqrstuvwxyz" (26) | 0.00434401 | 0.00001268 | **343x faster** |

**Observation:** `jstr_memmem` is consistently ~2x slower than glibc `memmem` for all needle lengths (glibc's memmem is already highly optimized with SSE2/AVX2). `jstr_strstr_len` is **127-5288x faster** than glibc `strstr` for needles ≥2 bytes (glibc's strstr is notoriously unoptimized). `jstr_strcasestr_len` is **25-343x faster** than glibc `strcasestr`.

---

## 7. Cross-Reference with OPTIMIZATIONS.md

| OPT # | Description | Estimated | Measured | Verdict |
|:---|:---|:---|:---|:---|
| **1a** | `strstr_comp` if/else chain fix | 15-30% + correctness | OOB reads eliminated (ASan); perf within noise on long needles | Done 2026-08-23 — was a correctness bug (UB for needles <3 bytes) |
| **2** | Wire/remove dead SIMD functions | see 3a/3b/3c | tolower/toupper wired + fixed; stpcpy as musl fallback; remaining dead defines removed where trivially dead | Done for ctype+stpcpy |
| **3a** | Wire `tolowerstr_len` SIMD dispatch | 300-1500% | **640%** (7.4x vs old path, 3.2x vs scalar naive) | Done 2026-08-23 |
| **3b** | Wire `tolowerstr_p` SIMD dispatch | 300-1500% | **400-510%** (5.0-5.1x vs old path) | Done 2026-08-23 |
| **3c** | Explicit SIMD `stpcpy` | 50-200% | Engages only without libc `stpcpy` (musl); glibc asm kept first by design | Done — fallback wiring |
| **5a** | `rmspn_from` redundant strlen | 10-50% | **80%** (1.8x) | Done 2026-08-23 — beat estimate |
| **5b** | `trimstart` single-scan | 20-80% | **90%** (1.9x via `strspn`) | Done 2026-08-23 — top of estimate |
| **5c** | `jstr_debug` redundant strlen | ~100% | Not micro-benchmarkable (stderr diagnostics) | Done — uses `j->size` |
| **5d** | `strset` double-scan | ~50% | Not fixable: length must be known before memset; any approach scans twice | Retracted — estimate invalid |
| **5e** | `strtok_ne` strlen per call | 10-40% | Not fixable without hidden state or API change (`ne` varies per call) | Retracted — API limitation |
| **5f** | `cat` double-iterate args | 30-50% | **-290%** (3.9x slower) | Confirmed — worse than estimated; double strlen + realloc overhead |
| **6b** | `insertafterallchr` single alloc | 100-900% | **127x** (0.727s → 0.0057s) | Done 2026-08-23 — two-pass backward rebuild |
| **6c** | Batch `memmove` in replace | 50-200% | ~1.1x (samelen vs regular) | Partial — same-length path is 10% faster, batch memmove would help more for unequal replacements |
| **7c** | SIMD for `memcspn`/`memspn` | 100-700% | **-65%** (0.49x for 1-char) | Inverted — simple `memchr` is faster for small accept sets; SIMD byteset pays off for 4+ chars |
| **7f** | Combined tolower+search for strcasestr | 40-80% | N/A (no tolower baseline to compare) | Not measurable — tolower+strstr is already 1000x slower than jstr_strcasestr |
| **11c** | Parallel coverage execution | 50-80% faster | Already implemented (`xargs -P`) | Done (was stale in OPTIMIZATIONS.md) |
| **12** | Missing benchmarks + glibc compare | — | Created bench-stpcpy.c, bench-strmisc.c | Partial — `bench-countchr.c` still missing |
| **12a** | Alias/load-motion local caching | 0-10% corrected | Builder -2.35% to +4.70% (noise, reverted); replace -3% to -7% on measured paths; `replace.h` GVN 123 → 50 | Kept for replace; builder reverted |

### Key takeaways

1. **`insertafterallchr_len` two-pass rewrite landed** — 127x (0.727s → 0.0057s). The former "single biggest bottleneck" is now in family with its siblings.
2. **tolower/toupper SIMD dispatch delivered** — 5.0-7.4x over the old path after also fixing the inverted NUL-detection loops inside the previously-dead SIMD code.
3. **strlen quick wins beat their estimates** — rmspn_from 1.8x, trimstart 1.9x.
4. **`jstr_memmem` underperforms glibc** — glibc's memmem is already SIMD-optimized. The jstr implementation uses a scalar two-way algorithm without SIMD pre-filtering (OPT §7a remains open).
5. **`jstr_strstr_len` massively outperforms glibc strstr** — 127-5288x faster. glibc's strstr is a known weak point.
6. **`jstr_cat` is slower than naive** — the double-strlen overhead (OPT §5f) is worse than estimated. `jstr_append_len` (which takes the length) is competitive.
7. **memspn byteset approach doesn't help for small accept sets** — the 32-byte lookup table setup overhead dominates for 1-3 char accept sets. A threshold-based approach (use `memchr` for ≤3 chars, byteset for 4+) would be optimal.
8. **Alias-local caching helped replace only** — Clang GVN `not eliminated` remarks in `replace.h` fell 123 → 50 and measured replace paths improved ~3-7%; the builder equivalent had no GVN reduction or measurable gain and was reverted.

---

---

## 8. Vendored musl vs normal dispatch vs SIMD vs scalar

Benchmarks: `bench-musl.c` (2026-08-23). 1MB haystack, match placed at end of buffer, 20 iterations per case, **best of 3 interleaved runs, absolute seconds** (same-run normalization proved noisier than raw times; scalar rows were rock-stable at ~5.6ms across sessions).

Five configurations:

| Config | What runs |
|:---|:---|
| `scalar` | naive byte-loop `memcmp` scan compiled into the bench binary (baseline) |
| `musl-forced` | `build-musl/lib`: `-DJSTR_TEST=1` + SIMD off -> 100% vendored musl code |
| `SIMD` | `build/lib`'s `jstr_internal_simd_memmem` — reachable via public API only for needles <= VEC_SIZE (16B), so its column equals jstr-normal there and is n/a beyond |
| `jstr-normal` | shipped `build/lib`: SIMD for needles <=16B, vendored musl twoway above; glibc `memrchr` |
| `glibc-direct` | direct `memmem()` call in-binary |

### memmem — seconds (lower is better)

| Needle | scalar loop | SIMD (<=16B) | musl-forced | jstr-normal | glibc-direct |
|:---|---:|---:|---:|---:|---:|
| 4B @ end | 5.63ms | **0.128ms** | **0.080ms** | 0.128ms (=SIMD) | 0.262ms |
| 8B @ end | 5.63ms | **0.119ms** | 0.151ms | 0.119ms (=SIMD) | 0.143ms |
| 32B @ end | 5.62ms | n/a | 0.085ms | 0.093ms (twoway) | **0.083ms** |
| 256B @ end | 5.72ms | n/a | 0.065ms | 0.073ms (twoway) | **0.063ms** |
| 32B no-match | 5.60ms | n/a | 0.091ms | 0.085ms (twoway) | **0.082ms** |

### Speed comparison

| Needle | scalar | SIMD | musl-forced | jstr-normal | glibc | n/x (normal÷musl) | musl Δ% vs normal |
|:---|---:|---:|---:|---:|---:|---:|---:|
| 4B | 1x | 44x | **70x** | 44x | 21x | 1.59 | +59% |
| 8B | 1x | **47x** | 37x | **47x** | 39x | 0.79 | -21% (normal wins) |
| 32B | 1x | n/a | **66x** | 60x | **68x** | 1.09 | +9% |
| 256B | 1x | n/a | **88x** | 78x | **91x** | 1.09 | +9% |
| 32B no-match | 1x | n/a | 62x | **66x** | **68x** | 0.93 | -7% (normal wins) |

(`n/x` > 1 means musl-forced is faster than the shipped path; Δ% positive = musl wins. Single-digit deltas are within run-to-run noise.)

### Short-needle sweep: lengths 1-16, two haystacks (is lt8 just memchr?)

Per-length best-of-3 (seconds over 20 iters). Two haystack shapes isolate *scanner* cost from *prefilter* cost:

- **Friendly** (`'a'` x 1MB): needle starts with `'n'` -> first-byte/mask prefilters skip everything until the match at the end. Measures scan+skip throughput.
- **Adversarial** (`'n'` x 1MB): every position passes the first-byte check; true match only at the end. Measures raw compare machinery.

`musl engine`: lengths <=4 take `memmem_lt8` (scalar rolling 64-bit window), >=5 take full twoway.

#### Friendly haystack (ms) — updated for the memchr prefilter (see below)

| Len | SIMD / jstr-normal | musl-forced | engine | glibc-direct | scalar |
|---:|---:|---:|:---|---:|---:|
| 1 | **0.077** | 0.074 | lt8 | 0.790 | 5.61 |
| 2 | **0.073** | 0.086 | lt8 | 0.364 | 5.60 |
| 3 | **0.073** | 0.085 | lt8 | 0.265 | 5.61 |
| 4 | **0.081** | 0.075 | lt8 | 0.262 | 5.61 |
| 5 | **0.075** | 0.222 | twoway | 0.205 | 5.61 |
| 6 | **0.072** | 0.200 | twoway | 0.179 | 5.66 |
| 7 | **0.071** | 0.180 | twoway | 0.157 | 5.61 |
| 8 | **0.075** | 0.150 | twoway | 0.145 | 5.62 |
| 9 | **0.073** | 0.156 | twoway | 0.141 | 5.60 |
| 10 | **0.073** | 0.147 | twoway | 0.130 | 5.61 |
| 11 | **0.081** | 0.133 | twoway | 0.126 | 5.61 |
| 12 | **0.076** | 0.126 | twoway | 0.119 | 5.60 |
| 13 | **0.075** | 0.119 | twoway | 0.112 | 5.62 |
| 14 | **0.073** | 0.115 | twoway | **0.107** | 5.65 |
| 15 | **0.075** | 0.121 | twoway | **0.105** | 5.60 |
| 16 | **0.074** | 0.116 | twoway | **0.101** | 5.66 |

#### Adversarial haystack (ms)

| Len | SIMD / jstr-normal | musl-forced | engine | glibc-direct | scalar |
|---:|---:|---:|:---|---:|---:|
| 1 | 0.079 | 0.088 | lt8 | 0.087 | 5.7 |
| 2 | **0.114** | 0.907 | lt8 | 0.787 | 55.8 |
| 3 | **0.114** | 0.904 | lt8 | 4.234 | 55.6 |
| 4 | **0.114** | 0.903 | lt8 | 4.226 | 56.0 |
| 5 | **0.125** | 3.996 | twoway | 4.232 | 55.8 |
| 8 | **0.113** | 4.013 | twoway | 4.228 | 55.7 |
| 16 | **0.118** | 4.017 | twoway | 4.228 | 56.0 |

(Lens 6,7,9-15 omitted from print for brevity: identical pattern - musl/glibc pinned at ~4.0-4.3ms, SIMD at ~0.11-0.13ms.)

#### Answer: yes - lt8's win was borrowed from memchr

1. **SIMD is completely insensitive to haystack shape**: flat ~0.11-0.13ms across every length on BOTH haystacks (vectorized pair-compare skips `'n'-heavy` regions as cheaply as `'a'`-regions).
2. **On the friendly haystack lt8 (1-4B) beats SIMD by ~35%** - but that is glibc's AVX2 `memchr` doing the skipping (`strstr-lt8.h` itself is a scalar rolling-window loop: one byte-load + shift + compare per iteration).
3. **On the adversarial haystack lt8 collapses to 0.9ms (7x slower than SIMD)** once it has to do its own byte-by-byte scanning, and twoway collapses to ~4.0ms (35x slower). glibc's own `memmem` degrades identically (~4.2ms) on this pattern.
4. **Revision of the earlier suggestion** to extend lt8 to <=8B: that would only help prefilter-friendly inputs; for candidate-dense inputs an extended lt8 would be *worse* than today's SIMD routing. The measured optimum stands: SIMD for <=16B everywhere, twoway above - except that non-SIMD builds could route 5-16B through repeated-memchr chunking instead of pure twoway (twoway's per-call table precompute costs ~0.04-0.15ms visible at short lengths even on the friendly haystack).
5. Adversarial L1 converges for all engines (~0.08-0.09ms): that row IS the memchr scan rate - confirming the decomposition.

#### Fallback swap landed (2026-08-23): non-SIMD builds never touch musl for memcasechr/strnchr

`jstr_memcasechr`'s no-SIMD branch now uses the memchr-twice idiom and `jstr_strnchr`'s uses `strchr` + bounds check; the vendored musl versions are no longer reachable from either dispatch. Measured swap in the no-SIMD build (per-call us, best of 3):

| Size | Case | musl (old) | new fallback | speedup | SIMD ref |
|---:|:---|---:|---:|---:|---:|
| 1MB | no-hit | 132 | 34.4 | 3.8x | 46.1 |
| 1MB | hit-end | 263 | 35.2 | 7.5x | 47.3 |
| 16MB | no-hit | 2147 | 1231 | 1.7x | 994 |
| 16MB | hit-end | 8593 | 1284 | 6.7x | 993 |
| 64MB | no-hit | 8623 | 5677 | 1.5x | 4158 |
| 64MB | hit-end | 17477 | 5391 | 3.2x | 4033 |

The new fallback even beats SIMD on cache-resident buffers (34 vs 46 us at 1MB) while staying ~25-35% behind it at DRAM sizes - exactly the single-pass-vs-two-pass trade-off documented above. Note: pre-swap musl rows elsewhere in this section carry some noise from a since-fixed benchmark-analysis bug (duplicate-label min-collapsing); their ordering vs SIMD was consistent across independent sessions.

### memcasechr: musl vs SIMD vs memchr-twice (`bench-memcasechr.c`, `bench-memcasechr-pos.c`, 2026-08-23)

Per-call microseconds, best of interleaved runs. Engines called through a volatile function pointer and needle alternates per iteration - REQUIRED because `jstr_memcasechr` is declared pure, letting GCC legally hoist identical-argument calls out of timing loops entirely (earlier numbers in this section suffered exactly that; see methodology note).

Haystack `'x'`, letter needle `'a'`/`'A'`; hits placed by position fraction:

**1MB (cache-resident):**

| pos | SIMD | memchr-twice | musl-forced |
|:---|---:|---:|---:|
| 0% | **0.13** | 17.70 | 0.10 |
| 1% | **0.56** | 19.18 | 1.49 |
| 25% | **11.09** | 23.48 | 34.63 |
| 50% | **22.82** | 29.35 | 68.78 |
| 90% | 42.41 | **33.23** | 124.65 |
| end | 48.58 | **41.19** | 139.00 |
| absent | 46.69 | **32.41** | 138.41 |
| ctl `'-'` / ctl `0xE9` | ~17-19 | ~16-19 | ~18-21 |

**32MB (out of cache):**

| pos | SIMD | memchr-twice | musl-forced |
|:---|---:|---:|---:|
| 0% | **0.81** | 1355.71 | 0.63 |
| 1% | **17.43** | 1326.46 | 46.32 |
| 25% | **487.01** | 1579.88 | 1165.90 |
| 50% | **967.25** | 1857.28 | 2332.45 |
| 90% | **1783.02** | 2429.91 | 4293.55 |
| end | **1948.66** | 2686.48 | 4639.63 |
| absent | **2091.26** | 2687.49 | 4698.52 |

No-hit size sweep (per call): 1MB - SIMD 46 vs idiom 34 (idiom wins cached); 16MB - SIMD 993 vs idiom 1242; 64MB - SIMD 4037 vs idiom 5566 (SIMD wins out-of-cache).

Observations:

1. **Non-letter and >=0x80 needles are degenerate**: every engine routes them to plain glibc `memchr` and all columns converge (~17 us cached, ~1.4 ms at 32MB). There is no non-ASCII story - nothing case-folds there.
2. **For ASCII letters SIMD is genuinely faster wherever it matters most**: linear cost stopping at the match; up to 100x over the idiom for early hits, and the fastest engine out-of-cache at EVERY position including full-miss.
3. **memchr-twice only wins one regime**: cache-resident buffers with late-or-absent matches, where its futile second pass is nearly free (~17-20 us floor) while still riding AVX2 widths. Out of cache its doubled DRAM traffic loses ~30% to single-pass SIMD.
4. **musl memcasechr is uniformly slowest** (~2-3x SIMD), just confirming it is a portability fallback.
5. **Methodology warning (bitten twice here)**: benchmark loops calling `pure`/`const`-attributed functions with identical arguments get their calls DELETED or HOISTED entirely by GCC at -O2 (symptoms: sub-100ns runs, or totals equal to exactly one call). Countermeasures now in these benches: volatile function-pointer indirection + alternating arguments + consuming sink in `bench.h`.

#### Raw compare cost: vector vs one-char (`bench-cmp.c`, standalone)

| Loop (1MB scan) | scalar 1-char/byte | SSE2 16-wide cmpeq+movemask | ratio |
|:---|---:|---:|---:|
| no-hit, all-hit, alternating (identical) | 0.47-0.53 ms (~0.5 ns/B) | 0.037-0.038 ms (**~0.036 ns/B**) | **13-14x** |

(Scalar compiled with `-fno-tree-vectorize`; GCC's auto-vectorized version lands at ~0.18ms = its own 4.9x.)

Takeaways:

1. **Hit density is irrelevant to the vector loop**: identical throughput at 0%, 50%, 100% match rates - `cmpeq`+`movemask` produce the mask wholesale, no per-candidate branch to mispredict. This is why the adversarial haystack costs jstr-normal nothing.
2. Engine-level ~50x over naive = raw width (13-14x) x eliminating per-candidate `memcmp` work on dense inputs (naive pays 56ms adversarial vs 5.6ms friendly). The SIMD memmem adds a second mask + shift + AND per block for its needle PAIR, landing at ~0.11-0.13ms vs the bare 0.037ms single-compare floor.

#### memchr prefilter for the SIMD engine — landed 2026-08-23

`jstr_internal_simd_memmem` now calls libc `memchr(NE[0])` once before entering the vector loop and starts scanning at that offset. Safe because the pair mask can only fire at/after the first first-byte occurrence; total bytes touched never exceed N.

A/B (best of 3 interleaved, same harness as above):

| Haystack | Before | After | Delta |
|:---|---:|---:|---:|
| Friendly, all lengths 1-16 | 0.111-0.120 ms | **0.071-0.081 ms** | **-32% to -38%** |
| Adversarial, lengths 1-16 | 0.113-0.129 ms | 0.114-0.115 ms | unchanged within noise (deltas are `100*(after-before)/before`, so negative = faster; every value here sits inside cross-session noise, i.e. no slowdown and no real gain) |
| Long needles (twoway path) | unchanged | unchanged | ✓ untouched branch |

Verdict: kept. The SIMD engine now matches or beats musl's lt8 numbers on the friendly haystack while keeping its flat adversarial profile - the "SIMD loses to lt8 for tiny needles" observation above is obsolete for the shipped build.

### memrchr — parity check

| Case | scalar | jstr-normal (=glibc) | musl-forced (vendored) |
|:---|---:|---:|---:|
| match mid-buffer | 2.82ms | ~4.8µs (**~590x**) | ~4.5µs (~590x, parity) |
| absent | 5.75ms | ~2.8µs (**~2050x**) | ~2.5µs (parity) |

### Observations

0. **Post-prefilter head-to-head: the SIMD engine now beats glibc `memmem` at every needle length 1-16B on BOTH haystack shapes** - friendly: 0.071-0.081 ms vs glibc's 0.100-0.782 ms; adversarial: 0.112-0.120 ms vs glibc's 0.087 ms (L1, near-tie) / 0.787 ms (L2) / ~4.2 ms (L3+). Only beyond VEC_SIZE does glibc still edge ahead (~5% at 32B, tie at 256B), where jstr uses twoway.
1. **All non-scalar engines are within ~2x of each other** — implementation choice matters far less than not being a byte loop (44-91x range).
2. **The vendored musl twoway is fully competitive**: it beats the shipped hybrid by up to 59% on 4B needles (where musl uses its `memchr`-prefilter lt8 path) and ties glibc for long needles. It is never more than ~25% behind anywhere.
3. **glibc `memmem` has high fixed overhead for tiny needles** (0.262ms at 4B — 2-3x slower than both jstr engines) but leads at >=32B. The shipped library cannot use it anyway: `JSTR_HAVE_MEMMEM` requires `_GNU_SOURCE` at library build time, which `scripts/compile` intentionally omits (enabling it on known-glibc builds relates to OPT §7a).
4. **The SIMD engine wins the 8B case outright** (47x vs musl's 37x) but loses the 4B case (44x vs 70x) — musl's single-`memchr` prefilter is hard to beat for very short needles. A threshold tweak (route <=8B to the lt8 prefilter instead of SIMD) is worth exploring (OPT §7a territory).
5. **musl memrchr matches glibc memrchr exactly** — the vendored copy costs nothing over libc.

---

## 9. Header generator: C parser vs Python

`scripts/parser/bench` (`make bench-parser`) compares the C lexer/parser
(`build/bin/jstrgen`) with the historical Python pipeline
(`scripts/gen_func.py | scripts/namespace_macros.py`). The benchmark pins itself
to CPU 0 with `taskset`, writes to `/dev/null`, and reports the median of 10
runs. Times are wall-clock milliseconds per run, lower is better.

| Benchmark | C min | C median | Python min | Python median | Speedup (median) |
|:---|---:|---:|---:|---:|---:|
| tiny (1 function, 2 processes) | 1.44 | 1.47 | 67.06 | 74.98 | **50.9x** |
| `string.h` gen-func + namespace | 4.98 | 5.42 | 94.12 | 96.13 | **17.7x** |
| `string.h` gen-func only | 3.38 | 3.81 | 49.54 | 56.94 | **14.9x** |
| musl `twoway.h` namespace only | 1.00 | 1.16 | 42.03 | 43.73 | **37.6x** |
| regular headers (12 files) | 28.37 | 30.44 | 1264.09 | 1309.95 | **43.0x** |
| all headers (20 files) | 37.53 | 39.45 | 1432.66 | 1574.15 | **39.9x** |

Notes:

- The Python pipeline pays interpreter startup twice per file. The `tiny` row
  isolates that cost; the single-large-header rows isolate parsing/codegen
  (~15-18x).
- The C generator emits ~24% fewer bytes on the full set (613,997 vs 811,649)
  because it no longer duplicates doc comments into generated wrappers. The
  full-pipeline speedup therefore includes less output work, not just faster
  parsing.
- The parser itself never calls `strlen`; generated convenience wrappers still
  contain `strlen(...)` calls as part of the emitted API.

---

## 10. Compiler-remark alias/load-motion experiment

Benchmarks: `bench-builder.c`, `bench-replace.c`. Updated 2026-11-27. Deltas use raw medians of 3 runs because the before/after builds were captured in separate sessions. Clang remark captures used `-O2 -std=c99 -Wall -Wextra -Wpedantic -Wsign-conversion -fPIC -D_XOPEN_SOURCE=700 -DJSTR_IMPLEMENTATION=1 -Rpass='.*' -Rpass-missed='.*' -Rpass-analysis='.*' -fdiagnostics-color=never -flto`; the diagnostic count below is GVN `load ... not eliminated` remarks.

| Scope | Median delta vs pre-patch | Clang GVN not-eliminated | Decision |
|:---|---:|---:|:---|
| Builder locals (`jstr_reservealways`, `jstr_internal_cat`, `jstr_cat`, `jstr_append_len`) | -2.35% to +4.70% (noisy; `jstr_reserve_append` regressed) | `builder.h`: 27 → 27 | Reverted |
| Replace locals (`jstr_rplcat_len`, `jstr_place_len`) | -3.43% (`rplc_len`), -4.03% (`rplcall_len`), -7.18% (`rplcall_len_samelen`, likely noisy) | `replace.h`: 123 → 50 (~59% fewer) | Kept |

Builder per-function median deltas for the full alias patch:

| Function | Delta |
|:---|---:|
| `b_simple_realloc_strcat` | +1.48% |
| `b_jstr_cat_batch` | +1.52% |
| `b_jstr_cat_j_batch` | -2.35% |
| `b_jstr_cat_j` | +0.00% |
| `b_jstr_cat` | -0.54% |
| `b_jstr_reserve_append` | +4.70% |
| `b_jstr_append_len` | -1.46% |
| `b_jstr_insert_len` | +0.71% |

Replace per-function median deltas for the kept patch:

| Function | Delta |
|:---|---:|
| `b_jstr_rplcchr_len` | -14.36% (untouched path; run noise) |
| `b_jstr_rplc_len` | -3.43% |
| `b_jstr_rplcall_len_samelen` | -7.18% |
| `b_jstr_rplcallchr` | +2.21% (untouched path) |
| `b_jstr_rplcall_len` | -4.03% |
| `b_jstr_count` | +0.10% (untouched path) |
| `b_jstr_insertafterallchr_len` | -0.64% (untouched path) |
| `b_simple_rplcall_naive` | -0.63% |

**Observation:** The builder alias patch did not reduce GVN remarks and had no measurable gain, so it was reverted. The replace patch cut `replace.h` GVN `not eliminated` remarks by ~59% and showed small but consistent gains on the measured replace functions; untouched replace functions moved within noise. There is no dedicated benchmark for `jstr_place_len`, so its retention is based on the same alias-local pattern plus the remark reduction.
