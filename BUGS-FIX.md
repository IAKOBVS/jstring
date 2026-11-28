BUGS-FIX: Summary of two previous fix suggestions
===============================================

Overview
--------
This document summarizes the two prior suggested fixes addressing ASan-reported heap-buffer-overflows in the regex replace/remove path (jstr_internal_re_rplcn_backref_len_from_exec and related entrypoints).

Fix #1 — Stale capacity check & duplicate pointer advance
-------------------------------------------------------
Problem
: The loop used the original *sz when deciding whether to reallocate. That ignored DST growth already written by prior replacements, causing under-allocation and OOB writes. Also, i.src_e was advanced twice during initialization (dead/duplicated statement).

Change
: Compute required capacity using already-written DST length and remaining SRC instead of stale *sz. Remove the duplicated i.src_e advance.

Key replacement (concept):

    /* Instead of using original *sz: */
    new_cap = (size_t)JSTR_DIFF(i.dst, *s) + (size_t)JSTR_DIFF(end, i.src)
              - (size_t)find_len + rplcwbackref_len + 1;

Effect
: Reallocation decision accounts for all prior expansions and remaining input; prevents loop under-allocation.

Fix #2 — Destructive full-buffer memmove and initial reserve
-----------------------------------------------------------
Problem
: An earlier memmove copied the entire SRC into the buffer tail (memmove(*s + *sz + 1, *s, *sz)). That memmove is destructive and can write into unallocated memory when initial reserve calculations are insufficient. It is redundant because subsequent logic copies only the necessary segments from SRC to DST.

Change
: Remove the destructive whole-buffer memmove. Use a safer initial reserve that ensures room for the split layout (SRC + NUL + DST) and the first replacement's worst-case expansion. Keep a tmpbuf fallback path when reserve fails.

Key points
:
- Initial new_cap should be conservative but not rely on dangerous memmove. Example:

    size_t new_cap = *sz * 2 + rplcwbackref_len - find_len + 2;

- If reserve fails, fallback to building result in a temporary buffer to avoid corrupting the input.

Testing & Impact
----------------
- Focused tests and minimal repros (tests/repro-replace-color.c) pass.
- Full ./test runs are improved but still show intermittent failures in 8 variants (regression tests relating to regex replace/remove under some ASan builds).

Remaining work / Recommendations
--------------------------------
1. Remove diagnostic fprintfs left in include/regex.h before committing final fixes.
2. If intermittent failures persist, implement a deterministic two-pass replacement strategy: scan to compute final size, allocate exact buffer, then perform replacements (most robust).
3. Add stress tests for repeated large backreference expansions and non-NUL regexec edge cases.

References
----------
- BUGS.md (full investigation, traces, repro steps)
- include/regex.h (primary edits: capacity math, memmove removal, duplicate advance removal)

Co-authored-by: Copilot <223556219+Copilot@users.noreply.github.com>
