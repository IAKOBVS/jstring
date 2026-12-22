# F10 - reverse helpers underflow the source pointer for length 0

**Finding:** `jstr_revcpy_len()` and `jstr_rev_len()` compute `src + len - 1`
before checking the length. For `len == 0` this forms a pointer one element
before the object: undefined behaviour even though the result is never
dereferenced (the copy loop runs zero times).

**Location:** `include/string.h:2468` (`jstr_revcpy_len`),
`include/string.h:2525` (`jstr_rev_len`).

## Expected vs actual

- Expected: `len == 0` writes the terminating NUL (revcopy) or does nothing
  (reverse) without touching the source pointer.
- Actual: the pointer arithmetic wraps one element below `p`. It is not
  dereferenced, so a plain build and ASan see nothing.

`jstr_revcpy_len` computes `src += src_len - 1` (an addition of an unsigned
offset), which clang's UBSan `pointer-overflow` check reports.
`jstr_rev_len` computes `s + sz - 1` (a pointer subtraction), which the same
check does not diagnose - so that half is documented as not detectable rather
than silently skipped.

## Command

Requires `./compile` first (the repro links the shared library for the few
helpers it does not instantiate). Run from the repo root:

```sh
clang -std=c99 -Wall -Wextra -O1 -g -fsanitize=undefined \
      -fno-sanitize-recover=all -D_XOPEN_SOURCE=700 -iquote include \
      test/reproduce/F10/repro.c \
      -Lbuild/lib -Wl,-rpath,$PWD/build/lib -ljstr -o /tmp/F10
/tmp/F10          # jstr_revcpy_len path
/tmp/F10 rev      # jstr_rev_len path
```

`-iquote include` (not `-I include`) is required so the header's own
`#include <string.h>` still resolves to the system header.

## Observed output

Before the fix, the revcopy path aborts in UBSan (exit 1):

```
$ /tmp/F10
jstr_revcpy_len(dst, buf, 0)
include/string.h:2471:6: runtime error: addition of unsigned offset to 0x7fff6b58d240 overflowed to 0x7fff6b58d23f
SUMMARY: UndefinedBehaviorSanitizer: undefined-behavior include/string.h:2471:6
```

The reverse path is not diagnosed (exit 0) even before the fix:

```
$ /tmp/F10 rev
jstr_rev_len(buf, 0)
```

After the fix both exit 0 (`dst[0]=0` for the revcopy path).

## Reproducibility

Deterministic. GCC's UBSan does not flag either expression (it did not report
in `build-asan-ubsan/`), so the repro uses clang. ASan alone cannot see it:
the invalid pointer is formed but never dereferenced, and the missing
object-bounds check is exactly what `-fsanitize=object-size` (excluded by the
sanitizer suite) would cover. For `jstr_rev_len` the pointer is formed by
subtraction, which clang's `pointer-overflow` check does not instrument, so
there is no sanitizer in the matrix that observes it.

## Fix

Early return on the zero length: write `'\0'` and return in
`jstr_revcpy_len`, return immediately in `jstr_rev_len`.
