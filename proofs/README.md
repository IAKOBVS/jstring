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

Example harness shape for the smallest target (the real, run harness is
`c/rev_len.c`; its `SZ_MAX`/unwind were lowered to 8/12 to fit the budget):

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

## CBMC results (2026-12-23)

Targets: `jstr_rev_len` (`string.h:2525`) and the memmem short-needle kernel
`jstr_internal_memmem_lt8` (generated from `internal/musl/strstr-lt8.h`,
reached from `jstr_memmem` for `1 <= ne_len <= 4`, `string.h:978-986`);
attempted but not closed: the full `jstr_memmem` dispatch TU and the Two-Way
backend. Harnesses: `c/rev_len.c`, `c/memmem_lt8.c`, `c/memmem_twoway.c`,
`c/memmem.c` (aggregator attempt). Same build scheme as above
(`cc -std=c99 -E -iquote include ...`); the kernel harnesses instantiate the
internal headers directly (`JSTR_INTERNAL_STRSTR234_MEMMEM` + `FUNC_NAME`;
`JSTR_IMPLEMENTATION` + `JSTR_INTERNAL_MUSL_FUNC_NAME`).

| Target | Configuration | Unwind | Properties | Result |
|---|---|---|---|---|
| `jstr_rev_len` | `sz <= 8`, exact-size heap buffer | 12 | 2893 | PROVED |
| `jstr_rev_len` | `sz <= 64`, exact-size heap buffer | 70 | - | BUDGET MISS (180 s) |
| `jstr_memmem` dispatch TU | `hs_len <= 6`, `ne_len <= 4` | 12 | - | BUDGET MISS (240 s + 300 s, with `--slice-formula` too) |
| `jstr_internal_memmem_lt8` | `hs_len <= 6`, `1 <= ne_len <= 4`, `hs_len >= ne_len` | 12 | 134 | PROVED |
| `jstr_internal_memmem_musl_exec` (Two-Way) | `hs_len <= 6`, `1 <= ne_len <= 6`, `hs_len >= ne_len` | 16 | - | BUDGET MISS (180 s) |
| Two-Way `_comp` | needle `"abababab"` (concrete, `NE_LEN=8`, `NE_PERIOD=2`) | 24 | 211 | PROVED |
| Two-Way `_exec` | needle `"aba"` (`NE_LEN=3`, `NE_PERIOD=2`), `hs_len <= 6` | 7 | 383 | PROVED (`--slice-formula`) |
| Two-Way `_exec` | needle `"abab"` (`NE_LEN=4`, `NE_PERIOD=2`), `hs_len <= 6` | 7 | 383 | PROVED (`--slice-formula`) |
| Two-Way `_exec` | needle `"ababa"` (`NE_LEN=5`, `NE_PERIOD=2`), `hs_len <= 6` | 12 / 7 | - | BUDGET MISS (330 s / 240 s, with `--slice-formula` too) |
| Two-Way `_exec` | needle `"ababa"`, `hs_len == 6` fixed (`HS_LEN=6`, contents nondet) | 7 | 381 | PROVED (`--slice-formula`) |
| Two-Way `_exec` | needle `"ababa"`, `hs_len == 5` fixed (`HS_LEN=5`, contents nondet) | 7 | 381 | PROVED (`--slice-formula`) |
| Two-Way `_exec` | needle `"ababab"` (`NE_LEN=6`), `hs_len == 6` fixed | 7 | 381 | PROVED (`--slice-formula`) |
| Two-Way `_exec` | needle `"abababa"` (`NE_LEN=7`), `hs_len == 7` fixed | 8 | 381 | PROVED (`--slice-formula`; unwind 7 failed only the harness needle-fill unwinding assertion) |
| Two-Way `_exec` | needle `"abababab"` (`NE_LEN=8`), `hs_len == 8` fixed | 9 | 381 | PROVED (`--slice-formula`) |

Asserted for `rev_len`: reversing twice is the identity, `s[i]` equals the
mirrored copy after one pass, and `sz == 0` is a no-op on a 1-byte buffer
(`--pointer-check` proves there is no `s + sz - 1` underflow). Asserted for
`memmem_lt8`: the result is NULL or in `[hs, hs + hs_len - ne_len]`, a
non-NULL result matches the needle and is the first occurrence, and NULL
implies no occurrence; every read stays inside the exact-size objects
(`--bounds-check`/`--pointer-check`).

Caller invariant (found, not assumed silently): the lt8 kernel requires
`hs_len >= ne_len`. Without it the harness reports real out-of-bounds reads
(`hs_len -= ne_len` wraps, `strstr-lt8.h:47`). `jstr_memmem` upholds it (early
`hs_len < ne_len` return, and `memchr` is bounded by `hs_len - ne_len + 1`),
so the harness assumes it; a future caller that violates it would read out of
bounds.

```sh
# rev_len (SZ_MAX 8 in c/rev_len.c)
cc -std=c99 -E -iquote include proofs/c/rev_len.c -o /tmp/rev_len.i
cbmc --function main --bounds-check --pointer-check --unwind 12 /tmp/rev_len.i

# memmem short-needle kernel
cc -std=c99 -E -iquote include proofs/c/memmem_lt8.c -o /tmp/memmem_lt8.i
cbmc --function main --bounds-check --pointer-check --unwind 12 /tmp/memmem_lt8.i

# Two-Way (did not close)
cc -std=c99 -E -iquote include proofs/c/memmem_twoway.c -o /tmp/memmem_twoway.i
cbmc --function main --bounds-check --pointer-check --unwind 16 /tmp/memmem_twoway.i
```

Tractability: the Two-Way state has a 256-entry shift table indexed by
nondeterministic bytes, and the full dispatch TU still contains that code even
when `ne_len <= 4` is assumed, so both stall in propositional reduction. Next
angles: fix the needle length (and content) per run, or split the Two-Way
`_comp` (table construction) from `_exec` and prove them separately.

The split was done: `c/memmem_twoway_comp.c` and `c/memmem_twoway_exec.c` make
the needle concrete per run (`NE_LEN`/`NE_PERIOD` knobs, `ne[i] = 'a' + i %
NE_PERIOD`), so the shift table holds constants. `_comp` at `ne_len = 8`
proves every write stays inside `t.u._t` and the table/byteset/suffix/period
postconditions; `_exec` then closes for `hs_len <= 6` with `ne_len` 3 and 4
(first-occurrence semantics and all bounds/pointer checks), and remains a
budget miss at `ne_len = 5` (formula too large, not a failed proof). The
executor's caller invariant stays `hs_len >= ne_len` as above.

The `ne_len = 5` blow-up is the symbolic haystack *length*, not the contents:
with `hs_len` fixed (`HS_LEN` knob, constant-size malloc, bytes still
nondeterministic) the same harness proves at `hs_len` 6 and 5 (381 properties
each). So `_exec` is proved for `ne_len` 3-5, with `hs_len` symbolic at the
smaller needle lengths and exact per run at `ne_len = 5`.

Recovering the general symbolic-`hs_len` result at `ne_len = 5` is tool-limited:
CBMC 6.11 has no `--k-induction`, and the only loop-splitting option,
`--incremental-loop`, proves bounded prefixes only, so it cannot establish the
unbounded property. The exact-length runs were extended instead: `ne_len` 6,
7 and 8 all prove with `hs_len == ne_len` (unwind 7 / 8 / 9 - the harness
needle-fill loop needs `ne_len + 1`), each with all 381 properties passing.
Runs are launched in the background and polled, not wrapped in `timeout`, per
the resource policy.

```sh
# Two-Way _comp, concrete 8-byte needle "abababab"
cc -std=c99 -E -iquote include proofs/c/memmem_twoway_comp.c -DNE_LEN=8 -DNE_PERIOD=2 -o /tmp/tw_comp.i
cbmc --function main --bounds-check --pointer-check --unwind 24 /tmp/tw_comp.i

# Two-Way _exec, concrete needle, nondeterministic haystack (repeat with -DNE_LEN={3,4})
cc -std=c99 -E -iquote include proofs/c/memmem_twoway_exec.c -DNE_LEN=3 -DNE_PERIOD=2 -DHS_MAX=6 -o /tmp/tw_exec.i
cbmc --function main --bounds-check --pointer-check --unwind 7 --slice-formula /tmp/tw_exec.i

# Two-Way _exec, ne_len 5 with a fixed haystack length (repeat with -DHS_LEN={5,6})
cc -std=c99 -E -iquote include proofs/c/memmem_twoway_exec.c -DNE_LEN=5 -DNE_PERIOD=2 -DHS_LEN=6 -o /tmp/tw_exec5.i
cbmc --function main --bounds-check --pointer-check --unwind 7 --slice-formula /tmp/tw_exec5.i

# same with -DNE_LEN=7 -DHS_LEN=7 -o /tmp/tw_exec7.i (--unwind 8) and
# -DNE_LEN=8 -DHS_LEN=8 -o /tmp/tw_exec8.i (--unwind 9)
```

## CBMC results (2026-12-23): SIMD helpers

Targets: the SIMD helpers themselves in `include/internal/simd.h`, reached
under `JSTR_TEST` from `include/string.h`. Harnesses: `c/simd_strchrnul.c`
(`simd.h:394`), `c/simd_memrchr.c` (`:710`), `c/simd_stpcpy.c` (`:152`),
`c/simd_countchr.c` (`:761`). Host is AVX2: `VEC_SIZE == 32`, `MASK` is
32-bit (`sizeof` check via the AVX2 branch), page size 4096.

Two-step approach, both recorded:

1. **Raw intrinsics** (`-march=native`, no `-I` model): CBMC 6.11 parses the
   code but has *no body* for the x86 builtins GCC expands to
   (`__builtin_ia32_pmovmskb256`, `__builtin_ia32_tzcnt_u32`), which it reports
   as hard failures. Classified **harness/tool limitation**, not a defect;
   the run is unsound and is not counted as a proof.
2. **ISA model** (`-I proofs/c/model`): `model/x86intrin.h` and
   `model/immintrin.h` shadow the system headers; `simd.h` stays unmodified.
   `__m256i` is 32 bytes and every primitive is modeled exactly at the byte
   level (`cmpeq` -> 0xFF lanes, `movemask` -> bit 7 per lane, wrapping
   add/sub, signed `cmpgt`, `tzcnt`/`lzcnt`/`blsr`/`popcnt` by definition).
   The aligned load/store models assert the 32-byte alignment precondition.
   Classification: helper logic proved **under an ISA model** (the
   instruction encodings themselves are outside CBMC).

Buffer bounds: NUL-terminated helpers get `VEC_SIZE` bytes of padding after
the NUL (`strchrnul`, `countchr`, `stpcpy` src), so the documented in-page
over-read is inside the object; `memrchr` and `stpcpy` dst use exact-size
objects to prove no over-read/over-write. Length is nondeterministic in
`0..2*VEC_SIZE`, contents (embedded NULs, high bytes) and `c` nondeterministic.
Each result is checked against a scalar reference with the same semantics.

| Target | Configuration | Unwind | Properties | Result |
|---|---|---|---|---|
| `jstr_internal_simd_strchrnul` | `n <= 64`, padded, AVX2 model | 70 | 3128 | PROVED (0 failed, ~3 min) |
| `jstr_internal_simd_memrchr` | `n <= 64`, exact-size, AVX2 model | 70 | - | BUDGET MISS (killed after ~18 min) |
| `jstr_internal_simd_stpcpy` | `n <= 64`, padded src, exact dst | 70 | - | BUDGET MISS (killed after ~18 min) |
| `jstr_internal_simd_countchr` | `n <= 64`, padded, AVX2 model | 70 | - | BUDGET MISS (killed after ~18 min) |

The three budget misses were killed, not failed: each had grown to
3.3-10.4 GB RSS with the machine at 31.6/32 GB used, so they were thrashing
at ~10% CPU rather than making progress. The byte-loop ISA model multiplies
the formula size (32 unrolled byte operations per primitive, per vector
iteration, under `--unwind 70`). Next angles: shrink `NMAX` to `VEC_SIZE` and
the unwind accordingly per harness, or implement the model with GCC vector
extensions if CBMC supports them (one SSA operation per primitive).

Finding (tooling): `agentic/check-resources.sh` assumes 4096 MiB per
concurrent run; observed RSS for the model-based proofs reached 10.4 GB, so
the estimate is too low for this workload - fan out fewer of these at once.

```sh
# proved run (model include first; -march=native selects AVX2 on this host)
cc -std=c99 -march=native -E -iquote include -I proofs/c/model proofs/c/simd_strchrnul.c -o /tmp/simd_strchrnul.i
cbmc --function main --bounds-check --pointer-check --signed-overflow-check \
  --unsigned-overflow-check --unwind 70 --unwinding-assertions /tmp/simd_strchrnul.i

# raw-intrinsic attempt (unsound: "no body for callee" failures)
cc -std=c99 -march=native -E -iquote include proofs/c/simd_strchrnul.c -o /tmp/raw.i
cbmc --function main --bounds-check --pointer-check --unwind 70 --unwinding-assertions /tmp/raw.i
```
