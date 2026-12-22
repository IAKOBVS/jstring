# vsprintf_maxlen under-estimates a plain field width

**Finding:** the fallback printf length estimator
(`jstr_vsprintf_maxlen`, used when `vsnprintf(NULL, 0, ...)` is unavailable
and always in `JSTR_TEST` builds) only counts a numeric field width when a
padding flag, a precision or `*` was seen (`is_pad`). A plain `%100d` is
estimated as a fixed-width int (~20 bytes), so `jstr_asprintf()` reserves a
24-byte buffer and `vsprintf()` writes 103 bytes.

**Location:** `include/builder.h:1431-1445` (width digits counted only
`if (is_pad)`) and `include/builder.h:1647` (`vsprintf` into the
under-reserved buffer). `jstr_vsprintf_maxlen` is at `include/builder.h:1239`.

**Introducing commit:** `3207a13b` (2024-03-29), the `if (is_pad)` guard
around width accumulation. It predates the review boundary (`2e2ef6c8`,
2026-06-21); the recent estimator work in `f7634700` did not cover plain
width.

## Expected vs actual

- Expected: `jstr_asprintf(&s, &sz, &cap, "[%100d]", 1)` returns success and
  produces a 103-byte string.
- Actual: the estimator returns ~23, a 24-byte heap block is allocated, and
  `vsprintf` writes 103 bytes: ASan reports `heap-buffer-overflow`, `WRITE of
  size 103`.

## Command

Run from the repo root with core dumps disabled:

```sh
ulimit -c 0
cc -std=c99 -Wall -Wextra -O1 -g -fsanitize=address \
   -iquote build/include/jstr test/reproduce/audit-vsprintf-width/repro.c \
   -Lbuild/lib -Wl,-rpath,$PWD/build/lib -ljstr -o /tmp/vsprintf-width \
   && /tmp/vsprintf-width; echo "exit=$?"
```

`repro.c` defines `JSTR_TEST 1` (forces the fallback estimator) and
`JSTR_IMPLEMENTATION 1` (the estimator is inline in the generated header).

## Observed output

```
=================================================================
==158963==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7bd31d7e0058
WRITE of size 103 at 0x7bd31d7e0058 thread T0
    #0 ... in vsprintf
    #1 ... in jstr_asprintf build/include/jstr/builder.h:1647
    #2 ... in main test/reproduce/audit-vsprintf-width/repro.c:27

0x7bd31d7e0058 is located 0 bytes after 24-byte region [0x7bd31d7e0040,0x7bd31d7e0058)
allocated by thread T0 here:
    #1 ... in jstr_reserveexactalways build/include/jstr/builder.h:343
```

## Root cause

`arg_len` is an `int` running upper bound. When the conversion has no
`is_pad` flag set, the digit case falls through to `cont_switch` without
adding the width, so `%100d` contributes only the int digit bound. Any width
larger than the type's digit bound (e.g. `%100d`, `%100s`, `%1000x`) makes
the estimate smaller than the real output.

## Reproducibility

Deterministic on any platform where the fallback estimator is compiled in
(`JSTR_TEST`, or no C99 `vsnprintf`). With `vsnprintf` available and
`JSTR_TEST` unset the estimator is exact and the overflow does not occur.

## Suggested fix direction (no code)

Accumulate the width regardless of `is_pad`: parse the digits whenever a
numeric run starts (after flags/precision/`*`), and add the resulting
`pad_len` to `arg_len`. Treat a negative `*` width as its magnitude (or
clamp at 0) instead of casting it to `size_t`.
