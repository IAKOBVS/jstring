# F14 - thousand separators ignore the base

**Finding:** `jstr_ulltoa_thousep_p()` groups digits in threes regardless of
`base`, and its `number <= 999` fast path is decided on the decimal value, not
on the rendered digit count. The result is a separator policy that is
meaningless outside base 10 and inconsistent even within one base.

**Location:** `include/itoa.h:237` (`if (number <= 999)` fast path) and
`include/itoa.h:242-260` (hard-coded `if (++n != 3)` grouping).

## Expected vs actual

For a "thousand" separator the grouping should either be base-aware
(base 10: 3 digits, base 16: 4, base 2: 4 or 8) or restricted to base 10.

| call | actual | expected |
|---|---|---|
| `jstr_ulltoa_thousep_p(999, buf, 2, ',')` | `1111100111` (no separators) | same grouping rule as the next row |
| `jstr_ulltoa_thousep_p(1000, buf, 2, ',')` | `1,111,101,000` | base-aware or no separators |
| `jstr_ulltoa_thousep_p(1000, buf, 16, ',')` | `3e8` | `3e8` is fine, but e.g. `0x1000` renders `1,000`, grouping hex by 3 |
| `jstr_ulltoa_thousep_p(1000, buf, 10, ',')` | `1,000` | `1,000` (correct) |

Note: the example in the findings table (`8` -> `1000` vs `16` -> `10,000`)
does **not** reproduce: both values are `<= 999`, so both take the fast path
and print `1000` / `10000`. The inconsistency is real but one decade higher
(999 vs 1000) because the fast-path threshold is value-based.

## Command

Run from the repo root (`build/` already built):

```sh
cc -std=c99 -Wall -Wextra -O2 -D_XOPEN_SOURCE=700 -DJSTR_DECL_ONLY \
   -include build/include/jstr/jstr.h -iquote build/include/jstr \
   test/reproduce/F14/repro.c -Lbuild/lib -Wl,-rpath,$PWD/build/lib -ljstr \
   -o /tmp/F14 && /tmp/F14
```

## Observed output (exit 0)

```
base 2      8 -> "1000" (4 chars)
base 2     16 -> "10000" (5 chars)
base 2    999 -> "1111100111" (10 chars)
base 2   1000 -> "1,111,101,000" (13 chars)
base 2  65535 -> "1,111,111,111,111,111" (21 chars)
base 16   999 -> "3e7" (3 chars)
base 16  1000 -> "3e8" (3 chars)
base 10  1000 -> "1,000" (5 chars)
```

## Root cause

`jstr_ulltoa_thousep_p` decides "no separators needed" from the decimal value
(`number <= 999`) and then inserts a separator every third *digit* produced by
the conversion loop, whatever the base is. Digit count is a function of
`base`, so the fast-path decision and the grouping rule disagree with the
rendered representation for every base other than 10.

## Reproducibility

Always (deterministic). No sanitizer needed.

## Suggested fix direction (no code)

Make the separator policy explicit per base: either apply separators only for
`base == 10`, or group by the base's digit width (4 for 2/16, 3 for 8/10...).
Decide the fast path from the number of rendered digits instead of the
decimal value, and update `jstr_internal_itoa_countudigits_*thousep`
(`include/itoa.h:74-104`) which reserves `dmax + dmax / 3` slots for the same
3-digit assumption.
