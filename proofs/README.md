# jstring formal-verification plan

Verdict (from `projects/LEAN-VERIFICATION-FEASIBILITY.md` §7):
**MODEL-ONLY** overall, **FEASIBLE-TARGETED** for the itoa, strnlen and
in-place-iterator invariants.

A full functional proof of the C implementation is not on the table: Lean has
no mature C-semantics front end, and most of jstring is SIMD, vendored musl,
libc delegation, file/regex I/O and UB-contract APIs (`_unsafe`, `_from`,
deliberate page-safe over-reads). The realistic ceiling is a Lean model of the
pure core, checked differentially against the C, plus invariants proved inside
that model.

## Chosen tools

- **Lean 4 + Lake** for the abstract model and the invariant proofs
  (`lean`/`lake`/`elan` are **not installed** in this workspace).
- **CBMC** for bounded C-level checks of the same functions (installed at
  `/usr/bin/cbmc`; harnesses under `c/`, results below).

No TLA+ model is added: these are sequential, side-effect-free functions, so
a state-machine spec would duplicate the Lean functions without adding
anything checkable.

## Candidates

| Candidate | Location | Why it is provable |
|---|---|---|
| `jstr_ulltoa_p` | `include/itoa.h:125` (digit helper `:55`) | Pure unsigned int -> base-2..36 digits; existing oracle `ref_ulltoa_p` in `test/unit/fuzz/itoa/itoa.c:14`. |
| `jstr_strnlen_loop` | `include/stdstring.h:349` | Bounded scan; must return `min(strlen(s), maxlen)` and never read past `maxlen`. |
| `jstr_strcasecmpeq_loop` | `include/stdstring.h:206` | Pure comparison loop; equality/antisymmetry and NUL-stop behaviour. |
| `jstr_memchrnul` | `include/string.h:327` | Result must lie in `[s, s+sz]` and point at `c` or the terminator. |
| Builder size arithmetic | `jstr_reservealways` `include/builder.h:256`, `jstr_append_len` `:701`, `jstr_assign_len` `:1052` | Invariants `sz < cap`, NUL at `sz`, contents preserved; realloc abstracted as a nondeterministic capacity. |
| In-place iterator | `include/internal/inplace.h:96,189,441,610,672` | Documented pre/postconditions (`inplace.h:61-95`), `dst <= src`, consumed/committed accounting. |
| `jstr_rev_len` / `jstr_strstrnul_len` | `include/string.h:2525`, `:1215` | Small pure extras: reverse is an involution; strstr returns a pointer in range matching the needle or `hs + hs_len`. |

## What would be proved

- `ulltoa`: for base `b` in `[2,36]`, the output is exactly the digit sequence
  of `n` (no leading zeros except `n = 0`), the returned pointer is one past
  the last digit, and `64` bytes always suffice for `unsigned long long`.
- `strnlen_loop`: `r = min(strlen(s), maxlen)`, and every read is within
  `[s, s+maxlen)`; in particular no read past a page boundary when the caller
  passes an exact length.
- `strcasecmpeq_loop`: reflexive, symmetric, and agrees with ASCII
  case-folding up to the first NUL.
- `memchrnul`: returns `s + i` with `i <= sz`, `s[i] == c` or `i == sz`, and
  minimal `i`.
- Builder: after every reserve/append/assign, `sz < cap`, `s[sz] == '\0'`,
  the prefix `[0, sz)` equals the reference concatenation, and capacity never
  shrinks below the required size when realloc succeeds.
- In-place iterator: the staged/committed window never overlaps unread input,
  `changed` equals the number of committed edits, and finalisation preserves
  all bytes outside edited ranges.

## How to run

Lean is not installed here, so the Lean model is not executable yet; the
CBMC harnesses under `c/` are (see "CBMC results"). Planned layout once
`elan` is available:

```
proofs/
  lakefile.lean      -- library JStr + executable conformance
  JStr/Basic.lean    -- pure models (ulltoa, strnlen, casecmp, memchrnul)
  JStr/Builder.lean  -- size arithmetic with an abstract realloc
  JStr/Inplace.lean  -- iterator state machine and invariants
  JStr/Conformance.lean -- emits JSON vectors for the C driver
  c/vectors.c        -- feeds the same vectors to the real headers
```

```
# 1. install the toolchain (not done here)
curl -sSf https://elan.lean-lang.org/elan-init.sh | sh
# 2. build the model and prove the invariants
cd proofs && lake build
# 3. differential conformance against the C
lake exe conformance > /tmp/vectors.json && ./c/vectors /tmp/vectors.json
```

CBMC can already be tried today on the smallest target (template, not yet
run):

```c
/* proofs/c/rev_len.c */
#include "string.h"
void check(void)
{
	size_t sz;
	__CPROVER_assume(sz <= 64);
	char *s = malloc(sz ? sz : 1);
	__CPROVER_assume(s != NULL);
	for (size_t i = 0; i < sz; ++i)
		s[i] = nondet_char();
	char *copy = malloc(sz ? sz : 1);
	__CPROVER_assume(copy != NULL);
	memcpy(copy, s, sz);
	jstr_rev_len(s, sz);
	for (size_t i = 0; i < sz; ++i)
		__CPROVER_assert(s[i] == copy[sz - 1 - i], "reverse");
	jstr_rev_len(s, sz);
	for (size_t i = 0; i < sz; ++i)
		__CPROVER_assert(s[i] == copy[i], "involution");
	free(s);
	free(copy);
}
```

```sh
cbmc --function check --bounds-check --pointer-check --unwind 70 \
  proofs/c/rev_len.c -I build/include/jstr -D_XOPEN_SOURCE=700 \
  -DJSTR_IMPLEMENTATION=1
```

The same shape applies to `ulltoa` (bound the value and the 64-byte output
buffer), `strnlen_loop` (bound `maxlen` and the allocated object) and the
in-place iterator (bound the input length and the edit count).

## CBMC results (2026-12-22)

Harnesses: `c/ulltoa.c` (`jstr_ulltoa_p`, `itoa.h:125`) and `c/strnlen.c`
(`jstr_strnlen_loop`, `stdstring.h:349`). Each TU is isolated to `macros.h` +
`struct.h` + the one target header, preprocessed with the repo's
`-iquote include` scheme (not `-I`, so libc `<string.h>` is not shadowed); the
`nondet_*` builtins are declared explicitly. `BASE` and `VALUE_MAX` are
compile-time knobs in `c/ulltoa.c`.

| Target | Configuration | Unwind | Properties | Result |
|---|---|---|---|---|
| `jstr_ulltoa_p` | base 2, full 64-bit value | 70 | 711 | PROVED |
| `jstr_ulltoa_p` | base 16, full 64-bit value | 70 | 711 | PROVED |
| `jstr_ulltoa_p` | base 10, value <= 0xFFFF | 8 | 713 | PROVED |
| `jstr_ulltoa_p` | base 36, value <= 0xFFFF | 8 | 711 | PROVED |
| `jstr_strnlen_loop` | maxlen <= 32, exact-size heap buffer | 34 | 262 | PROVED |

Asserted for `ulltoa`: the returned pointer is inside the 80-byte buffer,
`*end == '\0'`, at least one digit, every digit is `'0'..'z'` with value
`< base`, and the digit string parses back to the input (reference parser for
all bases, `jstr_atoull_len` additionally for base 10). Asserted for
`strnlen_loop`: with no NUL in an exact-size buffer the result is exactly `n`
(so the scan stops on the counter, not by reading `s[n]`), and for arbitrary
contents `r <= n`, no NUL before `r`, and `r == n || s[r] == '\0'`; all
dereferences pass `--bounds-check`/`--pointer-check` against the malloc'd
object.

```sh
# ulltoa (repeat with -DBASE={2,10,16,36}, -DVALUE_MAX=..., --unwind ...)
cc -std=c99 -E -iquote include proofs/c/ulltoa.c -DBASE=10 -DVALUE_MAX=0xFFFFULL \
  -o /tmp/ulltoa.i
cbmc --function main --bounds-check --pointer-check --unwind 8 --slice-formula /tmp/ulltoa.i

# strnlen
cc -std=c99 -E -iquote include proofs/c/strnlen.c -o /tmp/strnlen.i
cbmc --function main --bounds-check --pointer-check --unwind 34 /tmp/strnlen.i
```

Tractability: a nondeterministic base bit-blasts a variable 64-bit divider, so
the base is fixed per run. Shift bases (2, 16) close at the full 64-bit range
in ~10 s; the non-power-of-two bases (10, 36) need the divider and close only
with a 16-bit value bound (~4 s). Base 10 at a 32-bit bound did not finish in
180 s (stalled in propositional reduction), so it is recorded as a budget
miss, not a failed proof. Unwinding is sound because the digit loop strictly
decreases `number` (at most 64 iterations for base 2, 5 for base 10 at
16 bits), the reversal runs at most half that, and every assertion loop is
bounded by the buffer size; unwinding assertions are enabled by default and
all passed.
