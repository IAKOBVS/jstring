BUGS — Regex replace/remove ASan debugging

Summary
-------
Work focused on AddressSanitizer-detected heap-buffer-overflows reported while running the test suite. Failures were reproducible in regex replace/remove paths and traced to two hotspots:

- jstr_re_exec_len (include/regex.h)
  - regexec interactions with non-NUL-terminated buffers and REG_STARTEND can read past caller allocations.
- jstr_internal_re_rplcn_backref_len_from_exec (include/regex.h)
  - in-place memmove that copies SRC -> DST when SRC + NUL + DST share the same buffer can write out-of-bounds if capacity calculations (reserve) underallocate or when pointer arithmetic after realloc is incorrect.

What was tried
-------------
1. Reproduced failures under ASan, added diagnostic traces and gdb captures.
2. Conservative guards:
   - Added start_idx >= *sz early-return checks for many regex entrypoints to avoid invalid searches.
   - Added NORMALIZE_SZ helper to clamp *sz using available *cap (fallback to strlen) and invoked it at regex entrypoints accepting (char **s, size_t *sz, size_t *cap,...).
3. Safe-regexec experiments:
   - Temporarily attempted calling regexec on a NUL-terminated malloc copy of the provided buffer to avoid some regexec OOB reads. That memcpy itself led to other OOBs because *sz sometimes exceeded actual allocation.
   - Reverted to direct regexec calls and focused on normalizing sizes before calls.
4. Reserve and fallback changes for replace/backref:
   - Made conservative new_cap calculations to ensure room for initial in-place memmove (used *sz*2 + slack).
   - Added extra reserve attempts and a localized fallback: if an in-place memmove would be unsafe, allocate a temporary buffer, build result there and adopt it.
5. Iterative runs:
   - Running focused tests (scripts/test1) sometimes passed (test-regex-remove passed in isolation) but full ./test still showed ASan OOBs in jstr_re_exec_len across multiple build variants.

Current status
--------------
- Many tests improved and some regressions were fixed.
- Persistent ASan heap-buffer-overflows remain in jstr_re_exec_len during full-suite runs (test-regex-remove and related cases). The failures are reads inside regexec when invoked with provided buffer and size.
- NORMALIZE_SZ reduced some exposure to inconsistent *sz values, but it is a defensive measure and does not guarantee correctness for binary/non-NUL buffers.

Root cause hypothesis
---------------------
Two likely causes (not mutually exclusive):
1. regexec (especially with REG_STARTEND) may read beyond the caller-provided length on some platforms; callers that pass a buffer+size that do not include a terminating NUL are at risk unless a NUL-terminated temporary is used.
2. The library's in-place replacement logic depends on precise reserve/resize semantics and careful pointer recalculation after realloc. Any mismatch (off-by-one in reserve, wrong capacity accounting, or pointer arithmetic mistakes) can cause overlapping memmoves or underallocation leading to OOB writes/reads.

Recommended next steps
----------------------
Short-term (low-effort, iterative):
- Make jstr_re_exec_len create a temporary NUL-terminated copy only when it can be sized from *cap (avoid memcpy using *sz when *sz may exceed allocation). Use cap to decide safe copy length (cap - 1) and pass that to regexec with STARTEND. This avoids reading beyond allocation while avoiding memcpy OOB.
- Audit all places that call jstr_re_exec_len to ensure they supply correct cap where available.

Robust fix (larger change, recommended for correctness):
- Implement a two-pass rewrite for rplcn/backref routines:
  1) First pass: scan matches and compute exact final size (account for backref expansion).
  2) Allocate final buffer once with exact capacity and build replacements into it.
  This eliminates in-place overlapping memmove complexity and pointer-recompute pitfalls.

Additional suggestions
---------------------
- Remove or gate diagnostic fprintf traces behind a DEBUG macro to keep test output clean.
- Add more unit tests that create edge cases: non-NUL buffers (binary data), capacity smaller than size, large backref expansion patterns, and sequences designed to stress reserve() growth boundaries.
- Consider adding an invariant debug-mode assertion that validates *cap >= strlen(*s) + 1 when cap is non-zero to catch earlier corruption.

Files changed during debugging
-----------------------------
- include/regex.h
  - Added NORMALIZE_SZ helper and invoked it at regex entrypoints.
  - Adjusted regexec copy experiments (iterated between temporary-copy and direct call).
  - Conservative reserve math and temporary-buffer fallback for rplcn/backref.
- include/replace.h
  - Added start_idx >= *sz guards in multiple entrypoints.
- tests/test-regex-replace-isol.c
  - Adopted returned pointer into the jstr_ty result to avoid double-free in harness.

Original code (pre-fixes)
------------------------
The original implementation made these assumptions and used the following patterns that proved fragile:

- jstr_re_exec_len (include/regex.h)
  - Called regexec on caller-provided buffers with a length argument (REG_STARTEND used when available) but did not guarantee the buffer was NUL-terminated. Many POSIX regex implementations (or particular libregex builds) may read past the supplied byte count when operating on internal structures, so a non-NUL-terminated buffer can trigger reads beyond the allocation.
  - Relied on callers supplying a correct *sz that matched the allocated capacity; there was no capacity-based guard or normalization before calling regexec.

- jstr_internal_re_rplcn_backref_len_from_exec (include/regex.h)
  - Performed an initial in-place memmove: memmove(*s + *sz + 1, *s, *sz) to create space for DST after SRC. This assumes the reserve/grow logic provides at least (*sz * 2 + 1) bytes before the memmove.
  - Calculated new_cap conservatively but relied on jstr_reserve/jstr_reservealways semantics and precise pointer arithmetic after a possible realloc. If the reserve underallocated by one or pointers weren't recomputed correctly after realloc, the memmove could overlap or write beyond the allocation.
  - Expansion from backreferences used rm[] indexes and copied captured substrings directly; no two-pass size computation meant worst-case growth could be underestimated.

What the problem is
-------------------
- Unsound assumptions: original code assumed regexec would not read past caller-provided regions and that *sz always reflected actual allocation. Both were false in failing cases.
- In-place strategy fragility: doing an initial memmove in-place requires exact capacity guarantees and stable pointers; small underallocations or pointer miscalculations produce heap-buffer-overflows.
- Lack of explicit invariants: no checks asserted *cap >= *sz + 1 or validated rm[] contents before using them for copying, so corruption propagated silently until ASan caught it.

Recommendation summary
----------------------
For correctness, prefer one of:
- Two-pass replace/backref: scan matches to compute exact final size, allocate once, build into new buffer (safe, robust).
- Or, if keeping in-place algorithm: enforce strict invariants (cap-based normalization, cap-aware temporary copying for regexec, stronger reserve math, recompute pointers after realloc, and guard memmove with a fallback temporary buffer).

If you want this documented as a git commit and pushed locally, say "commit" and changes will be staged and committed with a standard message including a Co-authored-by trailer.

Reproduction steps
------------------
1. From repo root run: ./test (this runs four build variants and exercises ASan). Failures are easiest to observe with -g -O2 -fsanitize=address enabled.
2. To run a single failing unit locally: ./scripts/test1 /tmp tests/test-regex-remove.c -std=c99 -Wall -Wextra -Wpedantic -O2 -g -fsanitize=address -D_XOPEN_SOURCE=700
3. When ASan triggers, inspect the backtrace: most failures point to include/regex.h:jstr_re_exec_len (call site inside regexec) or to jstr_internal_re_rplcn_backref_len_from_exec for memmove writes.

Representative ASan trace (abbreviated)
--------------------------------------
==ABORTING
READ of size N at 0x... thread T0
#0 0x... in jstr_re_exec_len include/regex.h:LINE
#1 ... jstr_re_search_len include/regex.h:LINE
#2 ... jstr_re_rm_from_exec include/regex.h:LINE
#3 ... tests/test-regex-remove.c:LINE
Allocated by thread T0 here:
#0 0x... in jstr_reservealways include/builder.h:189

Concrete weaknesses in original code
-----------------------------------
- Calling regexec on a non-NUL-terminated buffer combined with REG_STARTEND can be unsafe on some libc implementations; regexec internals may access beyond the byte count given by rm->rm_eo/rm_so.
- The in-place initial memmove (SRC -> DST within same buffer) relies on an accurate capacity guarantee and stable data pointer across realloc. Any mismatch (off-by-one capacity, realloc failure, or missing pointer recompute) leads to overlap or out-of-bounds writes.
- No early normalization of *sz against *cap, nor consistent assertion that *cap >= *sz + 1 when cap is non-zero.

Small, tactical patches attempted
--------------------------------
- start_idx guards: early-return when start_idx >= *sz to avoid invalid searches.
- NORMALIZE_SZ(s, sz, cap): clamp *sz to cap-1 when cap known, else to strlen(*s). Applied to all regex entrypoints taking (char **s, size_t *sz, size_t *cap,...).
- Conservative reserve math: new_cap = (*sz)*2 + grow + 2 with additional reserve retry. Added a localized tmpbuf fallback path when in-place memmove would be unsafe.
- Temporary NUL-copy experiments for regexec: created a temporary NUL-terminated copy (safely sized whenever possible) to avoid regexec reading past provided region. Reverted when memcpy step itself became unsafe due to mismatched *sz vs allocation.

Why these changes helped but did not fully solve the issue
--------------------------------------------------------
- NORMALIZE_SZ prevents many cases where *sz exceeded allocation, reducing memcpy/regexec OOBs.
- Fallback tmpbuf avoids in-place memmove hazards when reserve underallocates at runtime.
- Remaining failures are intermittent across build variants and indicate either (1) regexec assumes access beyond the byte count on some platforms, or (2) some code paths still pass inconsistent cap/size information and the normalization fallback does not have enough context to always be correct.

Recommended robust plan (prioritized)
-------------------------------------
1) Two-pass rplcn/backref rewrite (highest confidence):
   - First pass: scan input, run regex matches, and compute exact resulting size (account for backref expansions).
   - Second pass: allocate a new buffer with exact capacity and build final string into it. Swap into *s and update *sz/*cap.
   - Advantages: eliminates complex in-place memmove logic and pointer-recompute errors; easier to reason about and test.

2) Harden jstr_re_exec_len defensively:
   - When called with a known cap, create a temporary NUL-terminated copy using min(cap-1, sz). Call regexec on that buffer and map STARTEND offsets appropriately. This avoids reading beyond allocation without assuming strlen correctness.
   - If cap is unavailable, fall back to using strlen but document behavior strictly for callers.

3) Add strong debug invariants and tests:
   - Debug-mode assert: if cap != 0 then cap >= *sz + 1.
   - Tests for non-NUL buffers: create a test harness that passes buffers containing NULs or no trailing NUL with explicit cap values and ensure regex functions do not read or write beyond cap.
   - Backref expansion fuzz tests: generate regexes and replacements with heavy backrefs to hit reserve/growth boundaries.

Suggested test additions (files/tests)
-------------------------------------
- tests/test-regex-nonul.c: exercise jstr_re_exec_len with buffers that lack trailing NUL but provide cap; verify no OOB.
- tests/test-rplcn-twopass.c: reference implementation that uses a two-pass approach to verify equivalence.
- Add ASan CI job that runs only the regex-related tests frequently to catch regressions early.

Minimal code snippets (for guidance)
------------------------------------
- Normalize size using cap:
  NORMALIZE_SZ(s, sz, cap);

- Safe regexec when cap present (pseudocode):
  if (cap && *cap > 0) {
    size_t safe = JSTR_MIN(*sz, *cap - 1);
    char *tmp = malloc(safe + 1);
    memcpy(tmp, *s, safe);
    tmp[safe] = '\0';
    call regexec on tmp; map offsets back relative to *s; free(tmp);
  } else if (*s) {
    /* fallback to strlen-based path */
  }

Operational notes
-----------------
- Keep diagnostic traces gated behind a debug macro (e.g., JSTR_DEBUG_EXEC) so full-suite logs remain readable.
- When making the two-pass change, add an internal helper that computes the expanded length for a single match given rm[] and replacement template; reuse it in both passes.

Timeline & authorship
---------------------
- Reproduction and first fixes performed during iterative ASan runs.
- Multiple experimental edits applied to include/regex.h and include/replace.h; tests adjusted only where harness issues (double-free) were discovered.

Next action
-----------
- If the priority is correctness: implement the two-pass rplcn/backref rewrite and add the suggested tests.
- If the priority is minimal churn: implement cap-aware safe-regexec and the remaining normalization guards, then re-run ASan-focused tests.

If you'd like this change committed, say "commit" and a commit will be created including a Co-authored-by trailer.