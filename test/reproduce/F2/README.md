# F2 - builder length overflow under ASan/UBSan

**Finding:** `jstr_append_len()` computes the capacity request as
`*sz + src_len + 1` without overflow checks. On an empty builder with
`src_len = SIZE_MAX` the sum wraps to 0, `jstr_reserve()` treats 0 as an
already-satisfied request, and the subsequent copy writes `SIZE_MAX` bytes
through a NULL destination.

**Location:** `include/builder.h:702` (`jstr_reserve(..., *sz + src_len + 1)`)
and `include/builder.h:704` (the unbounded write); the wrap is accepted by
`jstr_reserve` at `include/builder.h:293-301`; the copy bottoms out in
`include/stdstring.h:674` (`mempcpy(dst, src, sz)`). The same unchecked
pattern appears at `include/builder.h:480`, `:554`, `:879`, `:935`, `:996`,
`:1048`, `:1587`, `:1625`, `:1667`, `:1707`.

## Expected vs actual

- Expected: `jstr_append_len` returns an error (`JSTR_RET_ERR`) or aborts on
  an impossible request; it must never write through a wrapped size.
- Actual: reserve is a no-op (size 0 <= capacity 0), then the process aborts
  inside the copy when the sanitizers see the NULL destination.

## Command

Run from the repo root with core dumps disabled:

```sh
ulimit -c 0
cc -std=c99 -Wall -Wextra -O1 -g -fno-omit-frame-pointer \
   -fsanitize=address,undefined -fno-sanitize=object-size,alignment \
   -fno-sanitize-recover=all -D_XOPEN_SOURCE=700 -DENABLE_ASSERTS \
   -DJSTR_DECL_ONLY -include build-asan-ubsan/include/jstr/jstr.h \
   -iquote build-asan-ubsan/include/jstr test/reproduce/F2/repro.c \
   -Lbuild-asan-ubsan/lib -Wl,-rpath,$PWD/build-asan-ubsan/lib -ljstr \
   -o /tmp/F2 && /tmp/F2; echo "exit=$?"
```

(Flags mirror the repo's ASan+UBSan suite: `-fsanitize=address,undefined
-fno-sanitize=object-size,alignment -fno-sanitize-recover=all`.)

## Observed output (exit 1)

```
before: s=(nil) sz=0 cap=0
/home/james/.local/src/iakobvs-workspace/jstring/build-asan-ubsan/src/../../include/stdstring.h:676:17: runtime error: null pointer passed as argument 1, which is declared to never be null
exit=1
```

The repro passes a 4-byte source buffer and only a huge *length*: nothing is
written because the sanitizer aborts at the first copy call, so no memory
outside the process is touched (and the process dies immediately).

## Root cause

`*sz + src_len + 1` wraps modulo `2^64` when `src_len == SIZE_MAX` and
`*sz == 0`, producing 0. `jstr_reserve()` returns success because
`new_cap (0) <= *cap (0)`, so no buffer is allocated, and
`jstr_append_len_unsafe_p(NULL, 0, src, SIZE_MAX)` copies `SIZE_MAX` bytes to
NULL. With UBSan's `-fno-sanitize-recover=all`, the NULL-argument violation
is fatal; with ASan alone the interceptor would flag the oversized memcpy.

## Reproducibility

Always (deterministic) on 64-bit `size_t` under ASan+UBSan or ASan. The
plain build without sanitizers would segfault or corrupt memory instead of
reporting; the sanitizer build turns it into an immediate abort.

## Suggested fix direction (no code)

Reject the request before reserving: if
`src_len > SIZE_MAX - *sz - 1`, return `JSTR_RET_ERR` (or `jstr_reserve` could
take a checked-add helper). Apply the same checked arithmetic to every
`*sz + ...` reserve site listed above.
