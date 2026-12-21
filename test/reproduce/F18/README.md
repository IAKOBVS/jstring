# F18 - jstr_strstrnul(empty needle) returns the end of the haystack

**Finding:** `jstr_strstrnul(hs, "")` returns `hs + strlen(hs)` (the
terminating NUL), while `strstr(hs, "")` returns `hs`, and the library's own
`jstr_strstrnul_len(hs, hs_len, "", 0)` returns `hs`. The empty needle is
handled as "search for the NUL byte" instead of "matches at the start".

**Location:** `include/string.h:526-535`, specifically the else branch
`return jstr_strchrnul(hs, *ne);` at `include/string.h:532-533`.

## Expected vs actual

- Expected: `hs` (first occurrence of an empty needle is at offset 0),
  consistent with `strstr`, `memmem`, and `jstr_strstrnul_len`.
- Actual: `hs + strlen(hs)`.

## Command

Run from the repo root:

```sh
cc -std=c99 -Wall -Wextra -O2 -D_XOPEN_SOURCE=700 -DJSTR_DECL_ONLY \
   -include build/include/jstr/jstr.h -iquote build/include/jstr \
   test/reproduce/F18/repro.c -Lbuild/lib -Wl,-rpath,$PWD/build/lib -ljstr \
   -o /tmp/F18 && /tmp/F18
```

## Observed output (exit 0)

```
jstr_strstrnul(hs, "")        = hs+3
jstr_strstrnul(hs, "a")       = hs+0
jstr_strstrnul(hs, "z")       = hs+3
jstr_strstrnul_len(hs, 3, "", 0) = hs+0
strstr(hs, "")                = hs+0
jstr_strstrnul("", "")       = hs+0
```

(`hs = "abc"`; the `("","")` row is coincidentally correct because the
terminator of an empty haystack is `hs` itself.)

## Root cause

The fast path for needles shorter than two bytes calls
`jstr_strchrnul(hs, *ne)`. For `*ne == '\0'` that searches for the haystack's
terminator and returns it, instead of short-circuiting to `hs`. The
documented return ("first occurrence of ne, or the terminating NUL of hs")
is violated for the empty needle: its first occurrence is `hs`.

## Reproducibility

Always (deterministic). No sanitizer needed.

## Suggested fix direction (no code)

Special-case the empty needle (`if (!*ne) return (char *)hs;`) before the
`jstr_strchrnul` path, matching `strstr`/`memmem` and the `_len` variant.
