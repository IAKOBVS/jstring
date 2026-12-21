# F12/F13 - jstr_strcasecmp_len stops at NUL in libc builds

**Finding:** `jstr_strcasecmp_len()` is documented as comparing exactly `n`
bytes, but when the libc `strncasecmp` is available and `JSTR_TEST` is not
defined, it delegates to `strncasecmp`, which stops after the first matching
NUL byte pair.

**Location:** `include/stdstring.h:113-114` (libc branch) vs the contract in
`include/stdstring.h:96-107` ("Unlike jstr_strncasecmp(), this does not stop
at NUL bytes and always inspects all n bytes").

## Expected vs actual

For `a = "a\0b"`, `b = "a\0c"`, `n = 3`:

- Expected (documented): non-zero, the third byte differs (`'b'` vs `'c'`).
- Actual with `JSTR_HAVE_STRNCASECMP=1` and no `JSTR_TEST`: `0` (equal).

`jstr_memcasecmpeq("a\0b", "a\0c", 3)` returns `1` (not equal) - the
binary-safe reference.

## Command

Run from the repo root:

```sh
cc -std=c99 -Wall -Wextra -O2 -D_XOPEN_SOURCE=700 -I build/include \
   test/reproduce/F12-F13/repro.c -o /tmp/F12-F13 && /tmp/F12-F13
```

The `-D_XOPEN_SOURCE=700` is what makes `JSTR_HAVE_STRNCASECMP` evaluate to 1
(same flag the library build uses). The repro includes `jstr/stdstring.h`
directly with `JSTR_IMPLEMENTATION` so the branch is compiled in the repro
TU; no library is linked.

## Observed output (exit 0)

Default configuration (libc path, what a header-only user gets):

```
JSTR_HAVE_STRNCASECMP = 1, JSTR_TEST = 0
jstr_strcasecmp_len(a, b, 3) = 0   (documented: non-zero, all 3 bytes)
jstr_memcasecmpeq(a, b, 3)   = 1   (binary-safe reference)
strncasecmp(a, b, 3)         = 0   (libc, stops at NUL)
```

Same source with `-DJSTR_TEST=1` (the configuration `libjstr.so` is built
with, see `build.ninja` `cc_lib`: `-DJSTR_TEST=1`):

```
JSTR_HAVE_STRNCASECMP = 1, JSTR_TEST = 1
jstr_strcasecmp_len(a, b, 3) = -1   (documented: non-zero, all 3 bytes)
jstr_memcasecmpeq(a, b, 3)   = 1   (binary-safe reference)
strncasecmp(a, b, 3)         = 0   (libc, stops at NUL)
```

So the shipped library (built with `JSTR_TEST=1`) behaves correctly while a
normal header-only consumer build silently gets the NUL-stopping libc
semantics: production/test divergence.

## Root cause

The libc branch is selected on `JSTR_HAVE_STRNCASECMP && !JSTR_TEST`, but
`strncasecmp` is specified to stop at the first NUL in either string, which
contradicts this function's contract. The fallback loop
(`include/stdstring.h:116-120`) does compare all `n` bytes.

## Reproducibility

Always (deterministic) whenever `_XOPEN_SOURCE >= 600` (or equivalent) exposes
`strncasecmp` and `JSTR_TEST` is not defined. The library's own `build.ninja`
defines `JSTR_TEST=1`, which is why the test suite never sees this.

## Suggested fix direction (no code)

Do not route this function through `strncasecmp`; keep the byte-exact loop
(or use a binary-safe helper such as `jstr_memcasecmpeq`-style comparison)
for all configurations. If the libc fast path is kept, restrict it to cases
where the contract matches and document the difference.
