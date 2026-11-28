# Compiler-remarks benchmark analysis

## 1. Scope and method

- Date: 2026-11-27
- Command: `./bench/bench bench-builder.c bench-replace.c bench-memmem.c bench-musl.c`
- Repetitions: 3 after the baseline fix; tables below use the median unless stated otherwise.
- Build/flags used by `bench/bench`: `-march=native -O2 -std=c99`, linked against `build/lib/libjstr.so`.
- The baseline benchmark phase had no library source changes. The benchmark-only change was in `bench/bench-replace.c`: the naive replace baseline had been writing beyond `BUFLEN + 64` and crashing before its buffered output was flushed, so it now uses a dedicated `BUFLEN * 2 + 1` buffer.
- A follow-up alias/load-motion experiment is covered in §7: the builder part was reverted, and the replace part was kept.
- Raw per-run outputs were kept temporarily under `/tmp/jstr-bench-runs/`; the latest individual run outputs remain in `bench/result-bench-builder`, `bench/result-bench-replace`, `bench/result-bench-memmem`, and `bench/result-bench-musl`.
- Results are machine-specific and should be compared within this run set, not treated as replacements for the historical numbers in `BENCHMARKS.md`.

## 2. Verdict by compiler-remarks candidate

| Candidate from remarks analysis | Benchmark evidence | Verdict |
|---|---|---|
| Clang P1 alias/load-motion in builder | Full patch medians moved -2.35% to +4.70%; `builder.h` GVN `load ... not eliminated` stayed 27 → 27 | **Reverted**; no measurable gain and no diagnostic reduction |
| Clang P1 alias/load-motion in replace | Working naive baseline shows `jstr_rplcall_len` 122.1x and `jstr_rplcall_len_samelen` 141.8x faster; follow-up patch reduced `replace.h` GVN not-eliminated remarks 123 → 50 and improved measured paths ~3-7% | **Kept**; the large naive gap is algorithmic, but the alias-local patch is small, test-clean, and measurably positive |
| Long-needle twoway / SIMD prefilter | `bench-memmem`: `jstr_memmem` 1.58-1.66x slower than libc memmem; fresh `bench-musl`: jstr is 0.28-0.74x libc time across N4-N256/no-match | **Defer**; the fresh run does not show a long-needle regression large enough to justify a prefilter change |
| Targeted itoa/builder inlining | No existing `bench/itoa*.c`; builder bench does not isolate `jstr_reservealways` call overhead | **Not benchmarkable from current `bench/`**; do not implement from remarks alone |
| GCC LTO semantic-equality dedup | No A/B timing was run with/without LTO because that would require changing build flags/code paths | **Process caveat only**; verify symbols or benchmark both LTO modes before wrapper-level A/B tests |
| SLP/vectorizer diagnostics | Existing `bench-musl` shows SIMD `memrchr` 582x-2125x faster than scalar | **No new action**; explicit SIMD is already the high-value path |

## 3. Builder results

Median of 3 runs, seconds:

| Function | Median | Ratio |
|---|---:|---:|
| `b_simple_realloc_strcat` | 0.000183994 | 1.00x |
| `b_jstr_cat_batch` | 0.000282945 | 1.54x vs naive |
| `b_jstr_cat_j` | 0.000303421 | 1.65x vs naive |
| `b_jstr_cat` | 0.000314391 | 1.71x vs naive |
| `b_jstr_reserve_append` | 0.000536182 | 2.91x vs naive |
| `b_jstr_append_len` | 0.000697371 | 3.79x vs naive |
| `b_jstr_insert_len` | 0.004308692 | 6.18x vs `b_jstr_append_len` |

Analysis:

- The biggest builder gap is incremental append/insert, not batched `cat`.
- `b_jstr_reserve_append` is faster than `b_jstr_append_len`, showing that reserving once and using unsafe append avoids substantial per-iteration overhead.
- This is consistent with the Clang GVN/LICM cluster around builder pointers and lengths, but it does not prove which specific cause dominates. A future code experiment should compare local caching of `size`/`capacity` against the current implementation.

## 4. Replace results with working naive baseline

Median of 3 runs, seconds:

| Function | Median | Min | Max | Ratio vs naive |
|---|---:|---:|---:|---:|
| `b_jstr_rplcchr_len` | 0.000008949 | 0.000007567 | 0.000009292 | — |
| `b_jstr_rplc_len` | 0.000013448 | 0.000012419 | 0.000014124 | — |
| `b_jstr_rplcall_len_samelen` | 0.000718986 | 0.000626114 | 0.000878927 | 141.8x faster |
| `b_jstr_rplcallchr` | 0.000791206 | 0.000786071 | 0.000858683 | — |
| `b_jstr_rplcall_len` | 0.000835086 | 0.000782750 | 0.001145257 | 122.1x faster |
| `b_jstr_count` | 0.001322516 | 0.001320998 | 0.001325352 | — |
| `b_jstr_insertafterallchr_len` | 0.002306646 | 0.002293815 | 0.002338930 | — |
| `b_simple_rplcall_naive` | 0.101924871 | 0.100697698 | 0.110222370 | 1.00x baseline |

Analysis:

- The naive baseline is now present and stable enough for comparison.
- The very large gap comes from the baseline’s per-match `memmove`-the-tail algorithm; it is not evidence that GVN/LICM tuning is the main opportunity.
- Replace timings themselves are stable; `b_jstr_rplcall_len` has the widest spread at 1.46x across three runs, so small differences there should be treated cautiously.
- No similar naive baseline exists here for `insertafterallchr_len`, so that path remains without an equivalent-behavior comparator.

## 5. memmem / strstr results

Representative medians from `bench-memmem`, seconds:

| Needle | `jstr_memmem` | libc `memmem` | jstr/libc | `jstr_strstr_len` | libc `strstr` | jstr/libc |
|---|---:|---:|---:|---:|---:|---:|
| `a` | 0.000003957 | 0.000002510 | 1.58x | 0.000007476 | 0.000011452 | 0.65x |
| `ab` | 0.000004035 | 0.000002438 | 1.66x | 0.000007601 | 0.000040395 | 0.19x |
| `abc` | 0.000004161 | 0.000002563 | 1.62x | 0.000007709 | 0.000838353 | 0.01x |
| `abcd` | 0.000004201 | 0.000002608 | 1.61x | 0.000007906 | 0.000945407 | 0.01x |
| 26-byte alpha | 0.000004577 | 0.000002772 | 1.65x | 0.000007961 | 0.006722509 | <0.01x |
| 26-byte mixed | 0.000004197 | 0.000002664 | 1.58x | 0.000007939 | 0.006818973 | ~1.00x |

Analysis:

- `jstr_strstr_len` retains a huge advantage over libc `strstr` for most needles, matching the existing `BENCHMARKS.md` observation.
- `jstr_memmem` is consistently slower than glibc `memmem` on this adversarial `bench-memmem` setup, by roughly 1.6x.
- This supports the compiler-remarks conclusion that twoway/search loops are poor auto-vectorization targets, but it does not by itself show that a prefilter will win; that still needs a code experiment.

## 6. musl/normal/SIMD results

Median of 3 runs from `bench-musl`, seconds:

| Case | `jstr_memmem` | libc `memmem` | jstr/libc | scalar `memmem` |
|---|---:|---:|---:|---:|
| N4 | 0.000080424 | 0.000286008 | 0.28x | 0.005660453 |
| N8 | 0.000077889 | 0.000145299 | 0.54x | 0.005685003 |
| N16 | 0.000076730 | 0.000146729 | 0.52x | 0.005682654 |
| N32 | 0.000088995 | 0.000120407 | 0.74x | 0.005671348 |
| N256 | 0.000066960 | 0.000100074 | 0.67x | 0.005671221 |
| N_NOMATCH | 0.000082862 | 0.000116705 | 0.71x | 0.005791957 |

`memrchr` medians:

| Case | `jstr_memrchr` | scalar | Speedup |
|---|---:|---:|---:|
| R_MID | 0.000005294 | 0.003078653 | 582x |
| R_ABSENT | 0.000002917 | 0.006198847 | 2125x |

Analysis:

- In this fresh run the shipped dispatch wins at every listed case, including N32/N256/no-match.
- The previous run in this session showed jstr slightly behind libc on long cases; the difference is within this benchmark’s run-to-run variance, so a long-needle prefilter is **not** justified by the current data.
- `memrchr` confirms that explicit SIMD is already delivering the intended large speedup; no action is needed from vectorizer remarks.

## 7. Alias/load-motion patch experiment

The alias patch cached pointer/length values before reserve/copy sequences using readable locals (`buffer`, `old_len`, `old_cap`, `cap_now`, `new_buffer`; `old_sz`, `new_len`). The full patched tree was benchmarked 3× against the pre-patch tree with `./bench/bench bench-builder.c bench-replace.c`.

| Scope | Median deltas | Clang GVN `load ... not eliminated` | Decision |
|---|---|---:|---|
| Builder | `cat` -0.54%, `cat_batch` +1.52%, `cat_j` +0.00%, `cat_j_batch` -2.35%, `append_len` -1.46%, `reserve_append` +4.70%, `insert_len` +0.71% | `builder.h`: 27 → 27 | Reverted |
| Replace | `rplc_len` -3.43%, `rplcall_len` -4.03%, `rplcall_len_samelen` -7.18%; untouched paths within noise | `replace.h`: 123 → 50 (~59% fewer) | Kept |

After reverting the builder part, the final tree passed `./compile`, `clang-format --dry-run --Werror include/builder.h include/replace.h`, and `./test-check-fail`. Three final benchmark runs matched the pre-patch builder medians within run noise and retained the replace gains.

## 8. Final recommendation after benchmarking

1. **Do not apply the builder alias patch.** It did not reduce GVN remarks and produced no reliable timing gain; the `jstr_reserve_append` regression is enough to reject it.
2. **Keep the replace alias patch.** `jstr_rplcat_len` and `jstr_place_len` now use local `buffer`/length snapshots; `replace.h` GVN not-eliminated remarks dropped ~59%, measured replace paths improved ~3-7%, and the full suite passes.
3. **Defer long-needle prefilter work.** `bench-memmem` shows a libc gap, but the fresh `bench-musl` run does not show a consistent long-needle regression.
4. **Do not act on itoa inlining, SLP diagnostics, or GCC LTO inline misses.** Existing benches do not isolate them, and explicit SIMD already covers the strongest vectorization case.
