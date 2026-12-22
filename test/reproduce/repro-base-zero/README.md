# repro-base-zero - `jstr_ulltoa_p` with base 0 / base 1

**Finding:** Frama-C Eva reported a reachable division by zero in
`jstr_ulltoa_p()` when `base` is unconstrained
(`agentic/runs/2026-12-22-1028/repro-fixes/proofs/FRAMA-C-PLAN.md`, ranked
target 2.1 and pilot 1: "`base == 0` is reachable and hits `number % base` ->
**division by zero**").

**Reproduced: yes**, for both `base == 0` (UBSan: division by zero) and
`base == 1` (non-terminating loop -> ASan stack-buffer-overflow with a small
buffer).

**Fixed: yes** - `jstr_ulltoa_p()` now asserts `base >= 2 && base <= 36` with
`JSTR_ASSERT_DEBUG` (debug builds only; release code is unchanged). `run.sh`
builds with `-DENABLE_ASSERTS` and checks the assertion message for bases 0
and 1 in a child process instead of expecting a raw UBSan/ASan crash.

**Location:** `include/itoa.h:125` (`jstr_ulltoa_p`), `include/itoa.h:128-132`
(`LOOP_BASE`: `number % base` / `number /= base`), `include/itoa.h:145`
(`default: LOOP_BASE(base);` - the arm bases 0 and 1 take), reverse loop at
`include/itoa.h:147-155`.

## Documented precondition (quoted)

`jstr_ulltoa_p` (`include/itoa.h:117`):

> `@param base   Numeric base in [2, 36].`

Related contracts:

- `include/itoa.h:41` (`jstr_internal_itoa_digit`):
  `@param d Digit value in the range [0, base-1] with base <= 36.`
- `include/itoa.h:70-72` (`..._countudigits`): `@p base must be in [2, 36].`
- The checked wrappers, e.g. `include/itoa.h:328`:
  `@param base Numeric base in [2,36]; invalid bases yield JSTR_RET_ERR.`
  They enforce it via `JSTR_INTERNAL_itoa_chk_base` (`include/itoa.h:322-326`),
  covered by `test/unit/root/itoa-safe/itoa-safe.c:100,120-121`.

## Classification

Per the documented contract, `base == 0` and `base == 1` are **caller
errors**, not a library bug: `jstr_ulltoa_p` requires `2 <= base <= 36`, and
the Frama-C harness passed `any_uint()` unconstrained. The checked wrappers
(`jstr_ulltoa()` etc.) already reject both values with `JSTR_RET_ERR`. The
`_p` primitive, however, has no error channel and no guard, so a contract
violation turns into UB (`base 0`) or non-termination (`base 1`) instead of a
clean failure - that is the useful part of the finding.

## Expected vs actual

- Expected (in contract, `base` 2..36): digits are written, the result is
  NUL-terminated, and a pointer to the NUL is returned.
- Expected for an out-of-contract base: a documented error/assert, or at
  minimum a bounded, terminating write.
- Actual `base == 0`: `number % 0` in the `default` arm ->
  **UBSan division by zero**, process aborts (exit 1). Without UBSan on x86-64
  this is a `SIGFPE`.
- Actual `base == 1`, `number != 0`: `number % 1 == 0` and `number /= 1` never
  changes `number`, so the loop writes `'0'` forever - **non-termination**,
  observed as an ASan stack-buffer-overflow once `buf[128]` is exhausted.
- `base == 1`, `number == 0` happens to terminate and returns `"0"`.

## Command

From the repo root:

```sh
./test/reproduce/repro-base-zero/run.sh
```

It compiles `repro.c` against the real source header (`-iquote include`,
`#define JSTR_IMPLEMENTATION`) with the ASan+UBSan flags used by
`scripts/test-asan-ubsan`:

```sh
cc -std=c99 -O1 -g -fno-omit-frame-pointer \
   -fsanitize=address,undefined \
   -fno-sanitize=object-size,alignment -fno-sanitize-recover=all \
   -iquote include test/reproduce/repro-base-zero/repro.c -o /tmp/repro
```

## Observed output (before the fix, no assertion)

`base 0` (exit 1):

```
calling jstr_ulltoa_p(12345, buf, base=0)
include/itoa.h:145:11: runtime error: division by zero
```

`base 1`, `number = 12345` (trimmed; exit 1):

```
calling jstr_ulltoa_p(12345, buf, base=1)
==ERROR: AddressSanitizer: stack-buffer-overflow ... WRITE of size 1 ...
    #0 ... in jstr_ulltoa_p include/itoa.h:145
    ...
    [32, 160) 'buf' (line 33) <== Memory access at offset 160 overflows this variable
SUMMARY: AddressSanitizer: stack-buffer-overflow include/itoa.h:145 in jstr_ulltoa_p
```

`base 1`, `number = 0` (exit 0): `result: "0" (end-buf=1)`.

Controls (`base` 2/8/10/16/36, `number = 12345`) all exit 0 with
`11000000111001`, `30071`, `12345`, `3039`, `9ix`.

## Observed output after the fix

With `-DENABLE_ASSERTS`, `base` 0 and 1 (including `base 1, number 0`) abort
in the child process (SIGABRT, exit 134) with:

```
include/itoa.h:134:jstr_ulltoa_p(): assertion failed: base >= 2 && base <= 36: jstr_ulltoa_p: base must be in [2, 36]
```

The in-contract controls are unchanged.

## Reproducibility

Always, deterministically, on x86-64 with GCC 16.2.1 and ASan+UBSan:
`base 0` is immediate UB regardless of `number` (including 0), and `base 1`
with `number != 0` never terminates. The exact ASan message for `base 1`
depends on the destination size (a larger buffer delays the report; the
underlying defect is the unbounded write loop). Without sanitizers the
symptoms are `SIGFPE` (`base 0`) and stack corruption/segfault after the
endless write (`base 1`).

## Root cause

`jstr_ulltoa_p` switches on `base` (`include/itoa.h:134-146`) and its
`default` arm expands `LOOP_BASE(base)` (`include/itoa.h:128-132`) with no
validation of `base`. For `base == 0` the first `number % base` divides by
zero; for `base == 1` `number /= base` is a fixpoint for non-zero `number`,
so the `do/while` never exits. The checked wrappers validate the base before
calling `_p`, but `_p` itself (and its `lltoa`/`thousep` forwarders) does not.

## Fix plan

**Implemented: keep the contract, add a debug assertion (no API change).**
The assertion was added to `jstr_ulltoa_p()`; the base 2..36 reference test
lives in `test/unit/itoa/itoa-base-ref/`.

- Files/functions: `include/itoa.h`, at the top of `jstr_ulltoa_p`
  (`include/itoa.h:125`, before `char *start = buf;` at :133).
- Patch sketch:

  ```c
  char *start = buf;
  JSTR_ASSERT_DEBUG(base >= 2 && base <= 36, "jstr_ulltoa_p: base must be in [2, 36]");
  ```

  `JSTR_ASSERT_DEBUG` (`include/macros.h:479-490`) is compiled out unless
  `ENABLE_ASSERTS` is defined, so release code and performance are unchanged;
  test/sanitizer builds abort with `itoa.h:LINE:func(): assertion failed: ...`
  instead of UB. `jstr_lltoa_p` (`:178`) and the `thousep` forwarders inherit
  it through delegation.
- Tests to add: a `test/unit/itoa/` case that runs the `_p` converters over
  every base 2..36 against a reference converter (if not already covered by
  `test/unit/fuzz/itoa/itoa.c`), and an `ENABLE_ASSERTS` death check in this
  repro's `run.sh` that expects the assertion message for bases 0 and 1. The
  checked wrappers are already tested at
  `test/unit/root/itoa-safe/itoa-safe.c:120-121`.
- Verification: `./compile && ./test-check-fail`,
  `./scripts/test-asan-ubsan`, and
  `./test/reproduce/repro-base-zero/run.sh`.
- Risk: none for in-contract calls (debug-only check). Out-of-contract calls
  in debug builds abort earlier than before.

**Alternative: release-time guard.** Because `_p` returns `char *` with no
error channel, a guard must invent a fallback, e.g. `if (base < 2 || base >
36) { *buf = '\0'; return buf; }`. That silently hides caller bugs and changes
observable output, so it should only be chosen if callers are known to pass
untrusted bases; it would also need a unit test pinning the sentinel.

Note: bases above 36 are out of contract too but are not memory-unsafe - the
digit helper (`include/itoa.h:53-58`) emits characters past `'z'`, as its note
at `:50-51` says.
