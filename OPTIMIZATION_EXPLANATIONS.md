# jstring Optimization Explanations

Detailed explanation of each documented optimization, why it matters, and how the measured results compare to estimates.

See `OPTIMIZATIONS.md` for the full list and `BENCHMARKS.md` for raw data.

---

## Table of Contents

1. [3a/3b — Wire tolower/toupper SIMD dispatch](#1-3a3b--wire-tolowertoupper-simd-dispatch)
2. [5f — jstr_cat double-strlen](#2-5f--jstr_cat-double-strlen)
3. [6b — insertafterallchr per-occurrence realloc](#3-6b--insertafterallchr-per-occurrence-realloc)
4. [6c — memmove per occurrence in replace](#4-6c--memmove-per-occurrence-in-replace)
5. [7c — memspn byteset for small accept sets](#5-7c--memspn-byteset-for-small-accept-sets)
6. [7f — strcasestr tolower+search](#6-7f--strcasestr-tolowersearch)
7. [1b — memrchr path in memrcspn (fixed)](#7-1b--memrchr-path-in-memrcspn-fixed)

---

## 1. 3a/3b — Wire tolower/toupper SIMD dispatch

**Files:** `include/ctype.h:18-117`, `include/internal/simd.h:464-524`

### The problem

The scalar `jstr_tolowerstr_len` and `jstr_toupperstr_len` process one byte at a time:

```c
// include/ctype.h:47-53
void jstr_tolowerstr_len(char *s, size_t n) JSTR_NOEXCEPT
{
    unsigned char *p = (unsigned char *)s;
    for (; n--; ++p)
        *p = jstr_tolower(*p);
}
```

SIMD versions already exist in `simd.h` but are never called:

```c
// include/internal/simd.h:464-472
static VEC jstr_internal_simd_tolower_vec(const VEC v)
{
    const VEC gt_a = CMPGT8(v, SETONE8('A' - 1));   // v > 'A'-1
    const VEC lt_z = CMPLT8(v, SETONE8('Z' + 1));   // v < 'Z'+1
    const VEC is_lower = AND(gt_a, lt_z);             // mask of uppercase chars
    const VEC cvt = AND(is_lower, SETONE8('a' - 'A')); // delta (32) for uppercase only
    return ADD8(v, cvt);                               // add 32 only to uppercase
}
```

The SIMD version loads 16/32/64 bytes at once, creates a bitmask of uppercase characters using parallel comparisons, then adds 32 to exactly those bytes — all in a single cycle per vector width.

### Why measured is 220% not 300-1500%

The scalar loop is already auto-vectorized by GCC ≥15.1 and Clang ≥3.6 (the code has `JSTR_HAVE_TOLOWER_AUTOVECTORIZATION` guards). So the "scalar" baseline is not truly scalar — it's already partially SIMD. The explicit SIMD dispatch would provide consistent performance across all compiler versions and eliminate auto-vectorization heuristic overhead.

### What wiring would involve

Add `#if JSTR_HAVE_SIMD` dispatch in `ctype.h` that calls `jstr_internal_simd_tolowerstr_len` when available. The SIMD function handles alignment (scalar bytes until `VEC_SIZE`-aligned), bulk transform, and tail cleanup.

---

## 2. 5f — jstr_cat double-strlen

**File:** `include/builder.h:249-321`

### The problem

`jstr_cat` iterates variadic args twice:

**Pass 1** — compute total length:
```c
// include/builder.h:278-283
va_list ap;
va_start(ap, cap);
size_t arg_len = 0;
const char *arg;
for (; (arg = va_arg(ap, const char *)); arg_len += strlen(arg)) {}
va_end(ap);
```

**Pass 2** — copy via `jstr_stpcpy` (which re-`strlen`s each arg):
```c
// include/builder.h:255-258
for (; (arg = va_arg(ap, const char *)); p = jstr_stpcpy(p, arg)) {}
```

Every byte in every argument is scanned twice: once to measure, once to copy.

### Why it's 3.9x slower than naive

Naive `realloc` + `strcat` does 1 scan per arg (the `strcat` scans the already-copied tail to find NUL, but tails are short for incremental appends). `jstr_cat` pays:

1. `strlen` on all args (pass 1) — full scan of all argument data
2. A single `jstr_reserve` with total size (calls `realloc` once — good)
3. `stpcpy` re-`strlen`-ing each arg (pass 2) — another full scan

The double `strlen` doubles the scan cost. For short strings (common in path building), `va_arg` parsing overhead dominates further.

### What the fix would be

Use `memcpy` with known lengths in the second pass instead of `stpcpy`, or use a single-pass reserve-and-grow approach. `jstr_append_len` (which takes pre-computed lengths) avoids pass 1 and is competitive at 0.00077s vs 0.00122s for `jstr_cat`.

### What was done

Replaced variadic `jstr_cat`/`jstr_cat_j` with `static inline` versions taking a `jstr_cat_arg_ty[]` array + length. The caller provides `{.ptr, .size}` pairs, eliminating both strlen calls:

```c
// Old API (variadic, double strlen):
jstr_cat(&s, &sz, &cap, "hello", " world", NULL);

// New API (array, zero strlen):
jstr_cat_arg_ty args[] = {jstr_literal_init("hello"), jstr_literal_init(" world")};
jstr_cat(&s, &sz, &cap, args, 2);
```

The batch path (single call with all args) is **2x faster** than calling `jstr_cat` per-arg, and competitive with naive `realloc`+`memcpy`.

---

## 3. 6b — insertafterallchr per-occurrence realloc

**File:** `include/replace.h:141-156`

### The problem

```c
// include/replace.h:143-153
size_t off = 0;
const char *p;
while ((p = (char *)memchr(*s + off, c, *sz - off))) {
    off = JSTR_DIFF(p, *s);
    if (jstr_chk(jstr_insert_len(s, sz, cap, off, src, src_len)))  // may realloc!
        JSTR_RETURN_ERR(JSTR_RET_ERR);
    off += src_len + 1;
}
```

Each iteration calls `jstr_insert_len`, which calls `jstr_reserve` → `realloc`. After each insertion, the string data shifts, `*sz` grows by `src_len`, and the next `memchr` continues scanning. For N occurrences, this triggers up to N reallocations, each copying the entire string.

### Why it's ~900x slower

The `jstr_reserve` 2x growth strategy means each `realloc` copies the entire buffer. For many insertions, the buffer grows through several doublings. Total cost: O(N × sz) for copies + O(N) allocation calls. A two-pass approach (count occurrences → compute final size → single alloc → build result) would be O(sz) total.

This is the **single biggest bottleneck in the library**.

---

## 4. 6c — memmove per occurrence in replace

**File:** `include/replace.h:42-60`

### The problem

The in-place replacement macros do a `memmove` of the entire remaining string for each occurrence:

```c
// include/replace.h:42-50
#define JSTR_INTERNAL_INPLACE_RMALL(i, find_len)                         \
    do {                                                     \
        const size_t _n = JSTR_DIFF((i).src_e, (i).src); \
        if (jstr_likely((i).dst != (i).src))             \
            memmove((i).dst, (i).src, _n);           \
        (i).dst += _n;                                   \
        (i).src += _n + find_len;                        \
        (i).src_e += find_len;                           \
    } while (0)
```

`_n` is the distance from current scan position to end of haystack — "all remaining bytes." Each occurrence triggers a `memmove` of the entire tail. For K occurrences in a string of length N, total bytes moved: N + (N-find_len) + (N-2×find_len) + ... = O(N×K).

### Why measured is only 10%

The same-length path (`rplc_len == find_len`) skips the `mempcpy` but still does per-occurrence `memmove`. The estimated 50-200% improvement assumed batching would be implemented, but it wasn't — the TODO at line 62 reads: `/* TODO: optimize memory allocation for *all* functions. */`

Batching would accumulate match offsets, compute the final layout, and do a single `memmove` at the end.

---

## 5. 7c — memspn byteset for small accept sets

**File:** `include/internal/musl/stdstring.h:185-224`

### The problem

The byteset approach builds a 32-byte lookup table (256-bit bitmap) then scans byte-by-byte checking membership:

```c
// include/internal/musl/stdstring.h:201-204
size_t byteset[32 / sizeof(size_t)];
memset(byteset, 0, sizeof byteset);
for (; *c && BITOP(byteset, *(unsigned char *)c, |=); c++) {}  // build bitmap
for (; n-- && BITOP(byteset, *(unsigned char *)p, &); p++) {}  // scan
```

The `BITOP` macro computes `a[b / (8*sizeof*(a))] op= (size_t)1 << (b % (8*sizeof*(a)))` — two divisions and a shift per byte.

For single-char accept sets, `memspn` uses a simpler byte loop:
```c
if (!c[1]) {
    for (; *p == *c; p++) {}  // byte-by-byte comparison
    return (size_t)(p - a);
}
```

### Why it's slower than memchr for 1-3 char sets

1. **32-byte `memset` + BITOP loop setup** dominates for small character sets
2. **Each byte test** requires two divisions and a shift (the `BITOP` macro)
3. **The byte loop cannot be SIMD-vectorized** — it's serial with a branch per byte

`memchr` (used in the simple baseline) has a SIMD-optimized path in glibc/musl that processes 16-64 bytes per iteration. For 1-3 char accept sets, chaining 2-3 `memchr` calls or using a simple loop is faster than building a bitmap.

### What the fix would be

Use a threshold: `memchr` for ≤3 chars, byteset for 4+ chars. The byteset approach pays off when the bitmap setup cost is amortized over many distinct characters.

---

## 6. 7f — strcasestr tolower+search

**File:** `include/string.h:668-798`

### The current implementation

There is **no separate haystack preprocessing step**. The implementation combines tolower and search in a single pass using a tiered approach:

**Needle ≤8 bytes** (`jstr_strcasestr_len`, line 685):
```c
hs = jstr_memcasechr(hs, *ne, hs_len - ne_len + 1);  // SIMD first-char filter
if (hs == NULL || ne_len == 1) return (char *)hs;
return jstr_internal_memcasemem_lt8(hs, hs_len, ne, ne_len);  // word-at-a-time
```

The word-at-a-time path (`include/internal/musl/strstr-lt8.h:47-58`) packs up to 8 characters into a `uint64_t` after applying `jstr_tolower`, then slides a window over the haystack comparing full 64-bit words:

```c
uint64_t hw = 0, nw = 0;
const uint64_t mask = (uint64_t)-1 >> ((sizeof(uint64_t) - ne_len) << 3);
for (unsigned int n = ne_len; n--; hw = (uint64_t)hw << 8 | L(*hs++), nw = (uint64_t)nw << 8 | L(*ne++)) {}
for (hs_len -= ne_len, hw &= mask, nw &= mask; hw != nw && hs_len--; hw = (uint64_t)(hw << 8 | L(*hs++)) & mask) {}
return hw == nw ? (char *)(hs - ne_len) : NULL;
```

**Needle >8 bytes** — musl twoway algorithm with `jstr_tolower` as canonicalization.

### Why it's already ~1000x faster than naive

The estimated 40-80% improvement assumed a separate preprocessing step existed, but it doesn't. The current implementation:

1. **Non-alpha fast path**: If needle has no alphabetic chars, falls through to plain `jstr_memmem` (SIMD) — zero tolower overhead
2. **SIMD first-character filter**: `jstr_memcasechr` finds candidate positions in bulk
3. **Word-at-a-time comparison**: Up to 8 byte comparisons in a single 64-bit integer comparison
4. **Two-way algorithm**: For long needles, O(n/m) search complexity

The naive "tolower entire haystack then strstr" approach is ~1000x slower because it does a full haystack pass (tolower) + another full pass (strstr) vs jstr's single-pass approach.

### Why it's 2-4x slower than byte-by-byte for short needles

For needles ≤4 bytes, the two-way precomputation overhead (building period/peq tables) dominates the actual search. A simple `tolower`-per-byte loop avoids this overhead. But the advantage grows with needle length — for 26-byte needles, jstr is 2847x faster than glibc strstr.

---

## 7. 1b — memrchr path in memrcspn (fixed)

**File:** `include/internal/musl/stdstring.h:248-271`

### The problem

`jstr_internal_memrcspn_musl` with a single reject character used a byte-by-byte reverse loop:

```c
p += (n - 1);
for (; n && *p != *c; n--, p--) {}
return n;
```

A SIMD `memrchr` path existed but was disabled with `#if 1` and a TODO comment: `/* TODO: figure out why using memrchr fails test */`.

### The bug

The disabled code had an off-by-one in the return value:

```c
// WRONG: returns distance from END to match
return p ? (size_t)(end - p) : 0;

// CORRECT: returns distance from START to match (inclusive)
return p ? (size_t)(p - (const unsigned char *)s + 1) : 0;
```

**Example:** `s = "Xbcdef"`, `c = "X"`, `n = 6`

| Path | Calculation | Result |
|:---|:---|---:|
| Working loop | `n = 1` at exit | **1** (correct) |
| Disabled `memrchr` | `(s+6) - (s+0) = 6` | **6** (wrong) |
| Fixed `memrchr` | `(s+0) - (s+0) + 1 = 1` | **1** (correct) |

`memrcspn` returns the number of bytes from the start to the rightmost matching character (inclusive). The `end - p` formula computes the distance from the end instead.

### The fix

```c
// Fixed: p - s + 1 gives distance from start (inclusive)
return p ? (size_t)(p - (const unsigned char *)s + 1) : 0;
```

### Performance impact

`memrchr` (glibc) has a SIMD path processing 16-64 bytes per iteration vs 1 byte for the loop. Estimated **100-300%** on single-char reverse cspan with match near the start of long strings.
