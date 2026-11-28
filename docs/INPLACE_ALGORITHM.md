# In-place remove/replace algorithm

This diagram describes `jstr_internal_inplace_it_ty` in `include/internal/inplace.h` and how `replace.h` / `regex.h` drive it. The `phase` field uses `INIT`, `SCAN`, `STAGED`, `GROW`, `REBASE`, `REBUILD`, `DONE`, or `ERR`; `jstr_internal_inplace_init()` enters `SCAN`, so `INIT` is the enum zero value before initialization.

```mermaid
flowchart TD
    CALLER["Caller validates arguments<br/>early regex scratch-cap arithmetic is checked before init"] --> EARLY{"Overflow before init?"}
    EARLY -- "yes" --> EARLY_ERR["Return caller error<br/>no iterator/phase exists"]
    EARLY -- "no" --> INIT["INIT → SCAN: jstr_internal_inplace_init<br/>base/dst_base = base; dst/src/src_e = base + start_idx<br/>end = base + *sz; changed/find_len/prefix_len = 0<br/>prev_zero = 1; matched_at_end = 0"]
    INIT --> PRE{"n == 0 or caller range/no-op?"}
    PRE -- "yes" --> DONE_EARLY["DONE by early return<br/>no writes"]
    PRE -- "no" --> MODE{"Algorithm mode"}
    MODE -- "compact" --> SCAN["SCAN<br/>find next match from src_e to end"]
    MODE -- "grow / scratch" --> GROW["GROW: mark_grow<br/>caller checks final-size arithmetic and reserves"]

    SCAN --> FOUND{"Match found?"}
    FOUND -- "no" --> FINAL
    FOUND -- "regex error" --> ERR["ERR: mark_error<br/>return negative code; partial edits may remain"]
    FOUND -- "yes" --> STAGE["STAGED: jstr_internal_inplace_stage<br/>find_len = match length; prefix_len = match - src"]

    STAGE --> COMMIT["COMMIT or COMMIT_MANUAL<br/>move prefix to dst; emit replacement or skip caller-written bytes<br/>zero-advance when configured<br/>leave_staged(SCAN)"]

    GROW --> ALLOC{"Arithmetic and reserve OK?"}
    ALLOC -- "no" --> ERR
    ALLOC -- "yes" --> MOVED{"Buffer base moved?"}
    MOVED -- "yes" --> REBASE["REBASE: rebase(old_base)<br/>src/src_e/dst/dst_base/end re-anchored"]
    MOVED -- "no" --> KEEP["Keep cursors"]
    REBASE --> SETUP["Set scratch dst_base and rebuild cursors<br/>mark_rebuild → REBUILD"]
    KEEP --> SETUP
    SETUP --> REBUILD_LOOP["REBUILD loop<br/>mark_rebuild before regex matches; stage → STAGED"]

    REBUILD_LOOP --> RCOMMIT{"Replacement writer"}
    RCOMMIT -- "commit_ov" --> OV["commit_ov<br/>overlap-safe replacement emission; no zero-advance<br/>leave_staged(REBUILD)"]
    RCOMMIT -- "commit_manual" --> MANUAL["caller writes replacement<br/>commit_manual skips emit_len; leave_staged(SCAN)"]
    RCOMMIT -- "commit_manual_rebuild" --> MANUAL_REBUILD["caller writes replacement<br/>commit_manual_rebuild skips emit_len; leave_staged(REBUILD)"]

    COMMIT --> CURSORS["Refresh src_e = src; matched_at_end = (src_e == end)"]
    OV --> CURSORS
    MANUAL --> CURSORS
    MANUAL_REBUILD --> CURSORS
    CURSORS --> BOOK["jstr_internal_inplace_consumed<br/>changed += caller delta; finite n--;<br/>prev_zero = (find_len == 0);<br/>phase = SCAN unless already REBUILD"]
    BOOK --> STOP{"Stop condition?"}
    STOP -- "n == 0, scan guard,<br/>no match, or no progress" --> FINAL
    STOP -- "continue in compact loop" --> SCAN
    STOP -- "continue in rebuild loop" --> REBUILD_LOOP

    FINAL["FINALIZE or mark_done<br/>finalize moves tail dst ← src, writes *sz, sets DONE<br/>mark_done sets DONE without finalization"]
    ERR --> RET["Return error"]
```

## Memory structure visualizer

These snapshots use `"aXbXc"` with `X` as the match. Cell labels show buffer offsets; the trailing `NUL` is the terminator.

### Compact / equal-length path

```mermaid
flowchart LR
    subgraph S0["after init"]
        direction LR
        A0["0<br/>a"] --- A1["1<br/>X"] --- A2["2<br/>b"] --- A3["3<br/>X"] --- A4["4<br/>c"] --- A5["5<br/>NUL"]
    end
    subgraph S1["after stage at offset 1"]
        direction LR
        B0["0<br/>a"] --- B1["1<br/>X<br/>match"] --- B2["2<br/>b"] --- B3["3<br/>X"] --- B4["4<br/>c"] --- B5["5<br/>NUL"]
    end
    subgraph S2["after commit and finalize"]
        direction LR
        C0["0<br/>a"] --- C1["1<br/>Y"] --- C2["2<br/>b"] --- C3["3<br/>Y"] --- C4["4<br/>c"] --- C5["5<br/>NUL"]
    end
    S0 --> S1 --> S2
    P0["base, dst, src, src_e"] -.-> A0
    P1["end"] -.-> A5
    P2["match<br/>prefix_len = 1"] -.-> B1
    P3["dst, src<br/>after first commit"] -.-> C2
    P4["end, *sz = 5"] -.-> C5
```

### Grow / scratch path

```mermaid
flowchart LR
    subgraph LOW["low region: original source"]
        direction LR
        L0["0<br/>a"] --- L1["1<br/>X"] --- L2["2<br/>b"] --- L3["3<br/>X"] --- L4["4<br/>c"] --- L5["5<br/>NUL"]
    end
    subgraph HIGH["high region: scratch copy"]
        direction LR
        H6["6<br/>a"] --- H7["7<br/>X"] --- H8["8<br/>b"] --- H9["9<br/>X"] --- H10["10<br/>c"] --- H11["11<br/>free"] --- H12["12<br/>free"] --- H13["13<br/>free"] --- H14["14<br/>free"] --- H15["15<br/>free"]
    end
    subgraph EMIT["high region: after rebuild loop"]
        direction LR
        R6["6<br/>a"] --- R7["7..8<br/>YY"] --- R8["9<br/>b"] --- R9["10..11<br/>YY"] --- R10["12<br/>c"] --- R11["13<br/>NUL"]
    end
    subgraph MOVED["base after final move back"]
        direction LR
        F0["0<br/>a"] --- F1["1..2<br/>YY"] --- F3["3<br/>b"] --- F4["4..5<br/>YY"] --- F5["6<br/>c"] --- F6["7<br/>NUL"]
    end
    LOW --> HIGH --> EMIT --> MOVED
    BASE["base, src, src_e"] -.-> L0
    END["end"] -.-> L5
    DSTBASE["dst_base, dst"] -.-> H6
    CAP["capacity boundary"] -.-> H15
```

Invariants:

- `src <= src_e <= end` while scanning.
- `dst <= src` on compacting paths; `dst` may be in a high scratch region on regex grow paths or below a saved upper tail on replace grow paths.
- Grow paths either build the result in a high scratch region (`regex`) or keep the result low with a saved upper tail (`replace`); both end in `DONE`.
- `cap` is caller-owned; iterator helpers do not check capacity.
- Callers check size arithmetic before `reserve`/`reservealways`; early regex scratch-cap overflow returns before `init`, while post-init overflow calls `mark_error`.
- `stage` enters `STAGED`; `commit` and `commit_manual` leave it for `SCAN`, while `commit_ov` and `commit_manual_rebuild` leave it for `REBUILD`.
- `consumed` owns `changed`, finite `n`, and `prev_zero` bookkeeping; it preserves `REBUILD` and otherwise returns the loop to `SCAN`.
- `mark_grow`, `rebase`, `mark_rebuild`, `mark_done`, and `mark_error` set `GROW`, `REBASE`, `REBUILD`, `DONE`, and `ERR`; `finalize` moves the tail, publishes `*sz`, and sets `DONE`.
- `commit_ov` is overlap-safe and intentionally has no zero-advance step.
- Regex callers snapshot `matched_at_end` before `regexec`; commit helpers refresh `it.matched_at_end` from `src_e == end`.
