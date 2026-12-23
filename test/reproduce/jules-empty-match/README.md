# jules-empty-match - zero-length match iteration is still wrong at HEAD

**Finding:** the global regex remove/replace loops mishandle zero-length
matches in two ways:

1. **Duplicate match at end of string.** When the final match is zero-length
   and lands on the end of the haystack, the loop searches once more at the
   end and matches again. `$` therefore replaces/removes twice:
   `abc` -> `abcXX` instead of `abcX`.
2. **No suppression after a non-empty match.** A zero-length match that
   starts where the previous non-empty match ended must be skipped (POSIX
   `sed` behaviour). `b*` on `abc` yields 4 matches (`XaXXcX`) instead of 3
   (`XaXcX`).

Both affect `jstr_re_rmn_exec`/`_from_exec`, `jstr_re_rplcn_len_exec`/
`_from_exec` and the backreference replacement path
(`jstr_re_rplcn_backref_len_exec`, nmatch 10, `\0`).

**Location (HEAD):**

- `include/regex.h:273-279` - `jstr_internal_re_inplace_scan_guard()`, the
  at-end decision: `return mae ? !it->prev_zero : (it->src_e > it->end);`
  (`matched_at_end` is computed from the *search start*, not the match end,
  and `prev_zero` does not record *where* the zero-length match happened).
- `include/regex.h:740-750` - `jstr_internal_re_inplace_search()`.
- `include/regex.h:1106-1120` (`jstr_re_rmn_from_exec` loop,
  break at `:1113`) and `include/regex.h:1806-1860`
  (`jstr_re_rplcn_backref_len_from_exec` loop, break at `:1853`).
- `include/internal/inplace.h:438-447` - zero-advance byte copy after an
  empty match; `include/internal/inplace.h:288` - `prev_zero` update.

## Expected vs actual

Reference: GNU sed / POSIX global substitution semantics.

| call | expected (sed) | actual at HEAD |
|---|---|---|
| `rp($, "abc", "X")` | `abcX` (1 match) | `abcXX` (2 matches) |
| `rm($, "abc")` | changed 1 | changed 2 |
| `rp(b*, "abc", "X")` | `XaXcX` (3 matches) | `XaXXcX` (4 matches) |
| `rp_br($, "abc", "\0X")` | `abcX` | `abcXX` |
| `rp(x*, "abc", "X")` | `XaXbXcX` | `XaXbXcX` (control, passes) |
| `rp(a*, "bbb", "X")` | `XbXbXbX` | `XbXbXbX` (control, passes) |
| `rp(c*, "abc", "X")` | `XaXbX` | `XaXbX` (control, passes) |

sed references:

```sh
printf 'abc' | sed 's/$/X/g'   # abcX
printf 'abc' | sed 's/b*/X/g'  # XaXcX
printf 'abc' | sed 's/x*/X/g'  # XaXbXcX
printf 'bbb' | sed 's/a*/X/g'  # XbXbXbX
```

## Command

Run from the repo root (`./compile` first so `build/` exists):

```sh
ulimit -c 0
cc -std=c99 -Wall -Wextra -O2 -D_XOPEN_SOURCE=700 -DJSTR_DECL_ONLY \
   -include build/include/jstr/jstr.h -iquote build/include/jstr \
   test/reproduce/jules-empty-match/repro.c \
   -Lbuild/lib -Wl,-rpath,$PWD/build/lib -ljstr -o /tmp/jules-empty-match \
   && /tmp/jules-empty-match; echo "exit=$?"
```

## Observed output before the fix (exit 1)

```
FAIL $ -> X on abc                      expected "abcX", got "abcXX"
FAIL $ removed from abc                 expected changed=1, got changed=2
FAIL b* -> X on abc                     expected "XaXcX", got "XaXXcX"
FAIL $ -> \0X on abc (backref)          expected "abcX", got "abcXX" (sz=5)
PASS x* -> X on abc                     "XaXbXcX"
PASS a* -> X on bbb                     "XbXbXbX"
PASS c* -> X on abc                     "XaXbX"
```

## Observed output after the fix (exit 0, NOT REPRODUCED)

```
PASS $ -> X on abc                      "abcX"
PASS $ removed from abc                 changed=1
PASS b* -> X on abc                     "XaXcX"
PASS $ -> \0X on abc (backref)          "abcX"
PASS x* -> X on abc                     "XaXbXcX"
PASS a* -> X on bbb                     "XbXbXbX"
PASS c* -> X on abc                     "XaXbX"
```

The control rows show the all-empty-pattern case and the non-empty-match-at-end
case already behave like sed; only the two rules above are wrong.

## Introducing commit

The zero-length-match iteration was introduced by the google-labs-jules
commits "fix(regex): support empty/zero-length matches and empty haystacks"
on the current lineage: `d70fd519`, `072a4c75`, `3f3a0699`, `fae50ac7`
(2026-08-08, successive rebases of the same change; `prev_zero`,
`matched_at_end` and the zero-advance byte copy all appear there). The
current code is those semantics refactored into the in-place iterator
(`e4720040`, `cd00b8e7`, ...), so the defect class is still present at HEAD
even though the surrounding code was rewritten.

For completeness, the other jules commits in this range were re-checked
against HEAD:

- `41cf796d` / `1028d4a7` (pure attributes on `jstr_re_exec*`/`jstr_re_search`):
  fixed at HEAD - those functions are `JSTR_FUNC`, only genuinely pure
  helpers (`jstr_internal_re_notbol*`, `jstr_re_match*`) stay
  `JSTR_FUNC_PURE` (`include/regex.h:154,200,782,907`).
- `c4c8d437` (REG_NEWLINE skip loop): fixed - the skip loop is gone
  (`git log -S'Skip newline char'` -> `63348174 bug fix: regex`); the
  jules test case now passes at HEAD (`rm` -> `"\n"`, `rp` -> `b\nb`).
- `de56a8a9` (test-only: faster fuzz iterations, extra builder/io/regex/
  replace tests): no production defect class; the files were superseded by
  the `test/` layout migration.

## Reproducibility

Deterministic, no sanitizer needed. ASan+UBSan on 20k randomized
remove/replace/backref calls over empty-match-capable patterns found no
memory error - this is a semantic bug, not a memory-safety one.

## Fix plan

**Root cause:** `jstr_internal_re_inplace_scan_guard()` only knows whether the
*previous* match was zero-length (`prev_zero`), not whether it ended at the
end of the window or where the next empty match would land. Consequently
(i) after a zero-length match at end the scan is allowed to run again and
`$`/`a*`/`x*` match a second time at the same position, and (ii) an empty
match immediately after a non-empty match is counted instead of skipped.

**Files/functions:**

- `include/internal/inplace.h` - iterator state (`jstr_internal_inplace_it_ty`,
  `prev_zero` at `:26`, update at `:288`, zero advance at `:438-447`).
- `include/regex.h` - `jstr_internal_re_inplace_scan_guard()` (`:273-279`)
  and the two consumer loops (`:1106-1120`, `:1806-1860`).

**Patch sketch:**

1. Track the end offset of the previous match (e.g. `it->prev_end`) or a
   `prev_zero_at_end` flag set when a zero-length match is committed while
   `it->src_e == it->end`. In the scan guard, at end return "break" when that
   flag is set, in addition to the existing `!prev_zero` case.
2. In `jstr_internal_inplace_commit_advance()`, when `find_len == 0` and the
   previous match was non-empty and ended exactly here (`prev_end == src`),
   advance one byte without counting the match (skip), preserving the sed
   rule. Alternatively do it in the shared search helper before staging.
3. Keep the existing zero-advance copy so the iterator cannot loop.

**Tests to add:** extend
`test/unit/regex/regex-epsilon-advance/regex-epsilon-advance.c` with the
table above (`$`, `b*`, `x*`, `a*`, `c*`, empty haystack) asserting both the
returned match count and the resulting buffer, for the remove, replace and
backreference paths. Add a `$` case with a tight `cap` to keep the growth path
covered.

**Verification command:** `./compile && ./scripts/test regex-epsilon` (then
the full `./scripts/test`).

**Risk:** low-medium - match counts are observable API results, so existing
tests that codify the current (wrong) counts must be updated deliberately;
the guard change must not reintroduce an infinite loop for all-empty
patterns (covered by the `x*`/`a*` controls).
