# Implicit state machines in jstring

Audit of the library source (`include/**`), the header generator (`scripts/parser/**`) and
the build helpers (`scripts/gen-ninja`). This document is a decision aid; line numbers
refer to the tree at the time of the audit.

**Status update:** the confirmed bugs BU-2, BU-5, RE-6 (nmatch clamp), IO-2 and IO-8
have been fixed, along with the FTW child-error propagation and `STAT_ALWAYS` defects.
Repro tests live in `tests/contradictions/` and now pass. The findings marked
"Retracted reports" in that directory's README are not bugs under the documented
contracts.

Two machines have since been made explicit:

- **FTW traversal** (`include/io.h`): an internal result-state enum
  (`NEXT/RECURSE/SKIP_SIBLINGS/STOP/ERROR/FINISH`) with pure mapping helpers
  replaces the shared `action_stop` latch; STOP propagates by value and is
  collapsed to `0` at the public boundary. Pin: `tests/io/jstr_io_ftw_state.c`.
- **In-place remove/replace** (`include/internal/inplace.h`): a shared iterator
  object with an explicit `phase` enum (`INIT/SCAN/STAGED/GROW/REBASE/REBUILD/DONE/ERR`)
  and named stage/commit/consume/finalize helpers replaces all eight
  cursors-and-`goto start` loops in `replace.h` and `regex.h`. Pin:
  `tests/test-inplace.c`, `tests/test-replace.c`, `tests/test-inplace-iterator.c`,
  and `tests/internal/inplace/jstr_internal_inplace_phase.c`.

Other H/M items in this document remain open.

Risk legend:

- **H** — memory-safety or silent-corruption path reachable through normal API use.
- **M** — wrong results, fragile invariants, or config-dependent divergence.
- **L** — low impact / maintainability.

All paths are relative to the repository root. Line numbers refer to the working tree at
the time of the audit.

---

## 1. Consolidated inventory

### 1.1 Builder and buffer (`include/builder.h`, `include/struct.h`, `include/macros.h`)

| ID | State encoding | States and transitions | Key locations | Anomalies / races | Risk | Recommendation |
|---|---|---|---|---|---|---|
| BU-1 | `jstr_ty{data,size,capacity}` | UNINIT -> EMPTY -> ALLOCATED-EMPTY -> VALID -> FREED; `reserve*` grow, `empty` resets size only, `free` resets all | `struct.h:33-37`; `builder.h:41,94-102,177-208,346-355` | `data==NULL && cap>0` on failed `reserveexactalways` (`builder.h:293-299`); no invariant assertion in `builder.h`; shallow copy -> double free; cached pointers dangle | H | Keep representation; add one debug invariant helper at mutator entry/exit |
| BU-2 | `*cap` plus which reserve function was called | NOOP -> GROW(double) -> REALLOC -> OK/FAIL; modes geometric/exact/shrink are untracked | `builder.h:226-244,259-270,288-305,322-355` | `*cap = new_cap` written **before** realloc (`:294`); doubling has no overflow guard (`:232-233`); size arithmetic wraps at many call sites | H | Keep conditionals but make transactional and add checked arithmetic |
| BU-3 | `size` commit mode: managed vs `_unsafe_p` vs pop | managed writes authoritative size; `_p`/pop leave caller to commit | `builder.h:509-519,583-585,999,1025,424-426` | `jstr_internal_cat` does `*sz += arg_len` **before** copying (`:424`); pop functions read `s[sz]` relying on the unenforced capacity invariant | M | Keep; document "caller commits size" mode, add assertions |
| BU-4 | `va_list` two-pass plus format-parser enums (`base_ty`, `lflag`, flags) | va_start -> maxlen -> va_end -> reserve -> va_start -> vsprintf -> set size; parser flags/width/precision/conversion -> reset | `builder.h:1062-1298,1303-1545` | plain width `%10d` ignored -> undercount -> `vsprintf` overflow (`:1255`); `va_arg(ap,void*)` type UB (`:1278`); `errno_len` dead state (`:1142`) | H | Parser is already explicit; add width state, use `va_copy`, prefer `vsnprintf` sizing |
| BU-5 | `JSTR_DEBUG` / `JSTR_PANIC` | DEBUG implies PANIC; error return vs `errdie+exit`; debug/release divergence | `config.h:6-14`; `macros.h:86-89,467-525`; `builder.h:72-77` | `jstr_at` precedence bug — index discarded in all `JSTR_DEBUG=1` builds (`:73-74`); `JSTR_ASSERT_DEBUG` double-evaluates (`:470,472`); error paths untested in debug | H (`jstr_at`) / M | Fix precedence; keep as compile-time conditionals |
| BU-6 | Cached end/index pointers from `jstr_foreach`, `jstr_start/end/at` | computed -> invalidated by any realloc/free | `builder.h:46-77` | end pointer dangles after resize; `(j)`/`(i)` evaluated multiple times | M | Macro hygiene; document no-mutation rule |
| BU-7 | `JSTR_HAVE_SNPRINTF_STRLEN` | libc sizing vs fallback estimator | `builder.h:1042-1047`; `macros.h:977-982` | two implementations with different correctness (see BU-4) | M | Unify |

### 1.2 Regex (`include/regex.h`)

| ID | State encoding | States and transitions | Key locations | Anomalies / races | Risk | Recommendation |
|---|---|---|---|---|---|---|
| RE-1 | `jstr_re_ty{regex_t,cflags}`, no state field | UNINIT -> COMPILED / COMPILE_FAILED -> FREED -> re-COMPILED | `regex.h:185-188,201-207,328-340` | exec-before-compile / after-free UB; double free; `cflags` set before `regcomp` so a failed preg looks valid; recompile leaks; `regerror` on failed preg under PANIC | H | Explicit enum + `JSTR_RE_INIT`, guard comp/free/exec |
| RE-2 | Return-code convention | POSIX positive codes (comp/exec) vs 1/0/negative (replace) | `regex.h:27-29,47-98,117` | wrong checker silently misclassifies; `JSTR_RE_ERR_EXEC_HANDLE_LOOP` dead (`:100-107`) | M | Keep conditionals; unify documentation / status type |
| RE-3 | `REG_STARTEND` window dispatch | `sz==0` (clear STARTEND) / `sz>0` with local `regmatch` / `sz>0` with caller `pmatch` / no-STARTEND | `regex.h:41-43,407-434,539` | `JSTR_RE_EF_STARTEND` used unconditionally at `:539` but only defined under REG_STARTEND -> compile failure elsewhere; `sz==0` scans for NUL despite the "not NUL-terminated" contract; NULL `pmatch` guard only in one branch; caller `pmatch[0]` clobbered | H | Keep 3-way conditionals; add fallback define, normalize all branches |
| RE-4 | NOTBOL computation | idx==0 / newline / mid-line; `notbol` vs `notbol_inloop` differ at idx==0 | `regex.h:135-150,167-182` | two functions with contradictory semantics; `notbol_inloop` tested but unused; sticky caller NOTBOL | L-M | Keep pure function; delete/unify dead helper |
| RE-5 | In-place remove loop (`prev_zero`, `matched_at_end`, `n`, cursors) | guard -> INIT -> n==0/empty/n==1 -> AT_END/PAST_END -> MATCHED/NOMATCH/ERROR -> FINAL | `regex.h:637-707`, `replace.h:27-31` | `assert(*cap > *sz)` forbids `cap==sz`; zero-length match reports "removed 1"; state duplicated in RE-6 | M | Explicit iterator state enum shared with RE-6 |
| RE-6 | In-place replace/backref loop (cursors + `rplc` pointers + `s_old` rebase) | n==0 -> empty->remove -> backref detect -> check/single -> STAGE -> GROW/REBASE -> MATCHED -> FINAL | `regex.h:1075-1208,1361-1520` | **`nmatch>10` overflows `regmatch_t rm[10]`** (`:1105` + `:1136`); `rplc`/template pointers not rebased after realloc (`:1161-1165`); error path leaves `*sz` at partial offset (`:1155`); `new_cap=*sz*2+2` overflow (`:1107`) | H | Clamp nmatch; rebase all pointers; explicit staged iterator |
| RE-7 | Backref template scanners (strlen vs cpy) | valid `\digit`, invalid group, non-digit escape, trailing backslash | `regex.h:888-1045,1140,1175` | strlen treats trailing lone backslash as fatal, cpy treats it as literal -> behavior depends on window bounds | M | Keep scanners; share one pairing predicate |
| RE-8 | `JSTR_PANIC` + `JSTR_FUNC_PURE` | panic -> stderr I/O + `exit`; non-panic -> return | `regex.h:110-117,332-339,455,533`; `macros.h:876` | `match`/`match_len` marked pure but reach panic I/O -> UB/miscompile; config include order makes `JSTR_PANIC` in config.h ineffective | M | Drop PURE or make panic path non-I/O |

### 1.3 I/O and FTW (`include/io.h`)

| ID | State encoding | States and transitions | Key locations | Anomalies / races | Risk | Recommendation |
|---|---|---|---|---|---|---|
| IO-1 | `ftw_flags` + callback `tmp` + `action_stop` | file: CONTINUE/SKIP_SUBTREE -> next, SKIP_SIBLINGS -> break, STOP -> flag+return, else error; dir: CONTINUE -> recurse, others as above; root normalizes SKIPs | `io.h:1115-1124,1289-1290,1436-1457,1472-1492,1612-1636` | **STOP(0) equals JSTR_RET_SUCC(0)** -> STOP indistinguishable from success; **child `JSTR_RET_ERR` swallowed in ACTIONRETVAL branch** (`:1503-1507`); `goto do_fn` label missing and `JSTR_IO_FTW_STATE_NS` undefined (`:1182,1217`), masked by include order; SKIP_SUBTREE on a file is silently CONTINUE | H | Explicit `NEXT/RECURSE/SKIP/STOP/ERROR` enum + single dispatch; fix dead label |
| IO-2 | Shared `fulpath` buffer + per-frame `dirpath_len` offset | PARENT_PATH -> CHILD_PATH (append at offset); siblings overwrite | `io.h:1584-1599,1273-1278,1376-1377,1404-1421,1463` | **`end = dirpath + dirpath_len` uses slash pointer instead of base (`:1657-1658`) -> OOB basename length**; arithmetic before NULL check; root `"/"` skips stat -> callback gets uninitialized `st` (`:1595-1617`); config-dependent missing path fill; callbacks retain stale `dirpath`/`st` | H | Fix the two defects; keep offset-stack design with asserts |
| IO-3 | `d_type` vs `st_mode`; flags NOSTAT/STATREG/REG/DIR | CLASSIFY -> reg/dir/other; STATREG overrides NOSTAT | `io.h:1229-1263,1373-1393,1422-1467` | no `lstat` — symlink type flips with flags; symlink-to-directory recursion differs by config | M-H | Keep macros; add explicit `entry_kind` |
| IO-4 | `NONFATAL_ERR()` errno predicate | nonfatal -> optional func_match + func, return SUCC; fatal -> ERR | `io.h:1151-1152,1174-1217,1337-1347` | `close()` clobbers errno before check in ATFILE build (`:1335-1337`); nonfatal callback sees stale `ep` vs NULL at root | M | Evaluate errno immediately; fold into IO-1 error state |
| IO-5 | Signature tri-state `1/0/-1` | ELF -> text (BOM) -> inconclusive -> heuristics | `io.h:49-85,115-131,154-194,220-230` | BOM overrides later NULs; `isbinary_atleast` ignores `n` for the signature | L-M | Keep conditionals; document tri-state enum |
| IO-6 | iovec/write partial loop | WRITE_BOTH -> WRITE_NL -> DONE / ERR | `io.h:254-308` | two divergent compile-time machines (writev vs write); no EINTR retry | M | Keep; factor helper + EINTR |
| IO-7 | Read loops (`left`, `read_sz`) | READING -> DONE / IO_ERROR / EOF-error (collapsed) | `io.h:448-500,522-534,729-783` | EOF vs error indistinguishable; `st_size==0` procfs returns empty success; fd ownership differs across families | M | Keep loop; typed `read_result{OK,IO_ERROR,EOF}` |
| IO-8 | Grow-and-fill loops (readsystem/readstdin) | FIRST_READ -> FILL -> FULL -> GROW -> FILL -> TERMINATE | `io.h:885-938,960-991` | **short first read on pipe/terminal treated as EOF -> data loss (`:974`)**; dead `(size_t)-1` check (`:912`); empty input is ERR in `readsystem` but SUCC in `readstdin`; locked/unlocked stdio status mismatch | H | Explicit read-chunk iterator; loop until EOF |
| IO-9 | Tilde expansion | NO_TILDE -> HOME_UNSET -> EXPANDED | `io.h:807-822,844-861` | `~user` wrong; `strlen(s+1)` truncates at embedded NUL; `**s` read without `*sz>0`; HOME="" relies on wrap; getenv race | L-M | Keep; add `n==0` guard |
| IO-10 | fd/FILE* ownership | BORROWED (no close) vs OWNED (close on all paths) | `io.h:254-352,370-420,448-500,522-667,690-705,729-783` | fp writer does not flush (`:367`) while path writer checks fclose (`:417`); pclose status ignored on error paths | M | Keep; document ownership annotations |

### 1.4 Search, SIMD and vendored musl (`include/string.h`, `include/internal/musl/*`, `include/internal/simd.h`, `include/ctype.h`)

| ID | State encoding | States and transitions | Key locations | Anomalies / races | Risk | Recommendation |
|---|---|---|---|---|---|---|
| SS-1 | Two-Way compile state (`needle_len`, `_shift`, `_byteset`, `_suffix`, `_global_period`, `_memory0`) | byte-set/shift build -> two maximal-suffix passes -> periodic/non-periodic branch | `internal/musl/twoway.h:12-24,55-131` | empty needle -> `_suffix=SIZE_MAX`, period wraps; `(size_t)-1` "uncompiled" sentinel asserted but never set (`:164`) | M | Keep algorithm; add explicit compiled tag + `ne_len>0` guard |
| SS-2 | Two-Way execute (`memory`, `k`, `hs`) | skip phase / bad-char shift / resync / match / periodic-memory | `twoway.h:147-220` | relies on same CANON as compile; `memory` must be 0 for non-periodic | L-M | Keep; add debug assertions |
| SS-3 | Packed-word needle buckets (macro modes) | forward/reverse/NUL modes, `ne_len` 1..8 vs >=8 | `internal/musl/strstr-lt8.h:2-204` | mask shift UB for `ne_len==0` or `>8`; STRNSTR branch dead; `_8more` `unsigned int` truncates >4 GiB | M | Make variants explicit functions with asserts |
| SS-4 | Charset mode `c[0]/c[1]` plus direction | empty -> single-char fast path -> byteset scan; forward/reverse | `internal/musl/stdstring.h:242-364` | reverse cspan empty-set docs contradict returns (`0`/`n`) | L | Keep; fix docs |
| SS-5 | Word-at-a-time align phases | align-up -> word loop -> scalar tail (five helpers) | `internal/musl/stdstring.h:45-225` | `NO_SANITIZE_ADDRESS/THREAD` hides real OOB/races; safety relies on page size 4096 | M | Keep; narrow suppression, add page-boundary tests |
| SS-6 | Public needle-length bucket dispatch | length 0/1/2/<=8/>THRES -> libc / SIMD / lt8 / Two-Way | `string.h:844-868,898-949,1215-1407,1431-1541,2082-2163` | comp uses threshold 2 for strstr but exec uses VEC_SIZE (`:1505` vs `:1538`); exec takes `ne` separately from compiled `t`; build/test libc vs internal paths differ | H | One shared threshold; tag/validate compiled state |
| SS-7 | Opaque `jstr_twoway_ty._buf[0]` discriminant | short-mode length / compiled length / `(size_t)-1` sentinel | `struct.h:51-69`; `twoway.h:164` | sentinel never set; type-punned cast (strict-aliasing UB); short state reused as compiled reads garbage | H | Explicit `enum{UNCOMPILED,SHORT,COMPILED}` + real union |
| SS-8 | Compile-time SIMD lattice (`__AVX512BW__`/AVX2/SSE2, TZCNT/LZCNT/POPCNT/BLSR) | feature flags enable/disable helpers | `internal/simd.h:15-111,155-165,466,518-519,772-774` | AVX-512 lacks `CMPGT8/CMPLT8` -> case conversion silently scalar; dead flags (`:161,163`); hardcoded 4096 page | M | Define AVX-512 mask compares; consolidate flags |
| SS-9 | SIMD memmem (`n`, `matchm`, `off_s/off_e`, page guard) | memchr prefilter -> unique-pair select -> mask load -> candidate loop -> FIND_MATCH | `internal/simd.h:776-893` | **`ne_len>VEC_SIZE` overflows `memcpy(&nv,ne,ne_len)` (`:852`)**; only the public caller guards (`string.h:850`); alignment invariant fragile | H | Internal precondition guard/assert |
| SS-10 | SIMD mask scans (`off`, `m`, `zm`, `goto ret_early`) | align-down load -> mask scan -> early result verification | `internal/simd.h:183-460` | `c=='\0'` handling consistent but subtle; over-reads hidden by sanitizer suppression | L-M | Keep; add page-boundary tests |
| SS-11 | Reverse SIMD memrchr | full-vector loop -> scalar tail | `internal/simd.h:487-512` | none (in-bounds guard + tail) | L | Keep — model implementation |
| SS-12 | Case-conversion vector gate | scalar prefix -> aligned vector loop -> scalar tail | `internal/simd.h:604-770`; `ctype.h:46-58,86-100,122-137` | absent on AVX-512; `JSTR_HAVE_TO*_AUTOVECTORIZATION` unused | L-M | Add AVX-512 compares |
| SS-13 | Alpha/non-alpha dispatch | non-alpha -> libc char search; alpha -> SIMD/strcspn/musl | `string.h:119-220,390-400,1218-1225,1371-1382` | none material | L | Keep |
| SS-14 | `jstr_countchr(c==0)` | SIMD counts NUL and over-reads; scalar returns 0 | `string.h:1971-2003`; `simd.h:541-546` | **semantic divergence + read past terminator** | H | Guard `c==0`; add test |

### 1.5 Replace and parser (`include/replace.h`, `scripts/parser/*`)

| ID | State encoding | States and transitions | Key locations | Anomalies / races | Risk | Recommendation |
|---|---|---|---|---|---|---|
| RP-1 | `jstr_internal_inplace_ty{dst,src,src_e}` + `goto start` primed pump | SEARCH -> COPY -> FINALIZE; pre-found match jumps into loop body | `replace.h:27-58,552-571,621-636,729-744,925-940,1304-1324,1554-1579` | hidden "match already found" control state; `find_len==0` would infinite-loop; equal-length `mempcpy` UB if rplc aliases `*s` | M | Replace goto with `have_pending_match` flag + named commit helper |
| RP-2 | Two-pass count/grow/rebuild (`cnt`, `rd`, `wr`) | COUNT -> RESERVE -> REBUILD -> FINAL | `replace.h:192-228,283-335` | `offs` malloc after reserve (`:300-307`) -> partial state on failure | L-M | Keep; reorder malloc |
| RP-3 | `n` / `(size_t)-1` sentinel | n==0 -> bounded -> all; `n` reused as loop counter then overwritten with `changed` | `replace.h:622,1137,1305,1595,1626` | `(size_t)-1` means both "all" (input) and "error" (output); `n--` wraps after a failed loop | L | Keep; add `JSTR_N_ALL`, separate `todo` |
| RP-4 | `start_idx` vs `*sz` guard, inconsistent | guarded no-op vs proceed | `replace.h:81,109,385,442,496,550,618,727,925,986,1014,1209,1297,1475,1540,1998` | **`start_idx>sz` underflows `*sz-start_idx` (`:1014`) and `JSTR_DIFF(end,i.src_e)` (`:1305`); `stripspn_from` unguarded (`:925`)** -> OOB | H | One shared `JSTR_INPLACE_RANGE_OK` guard everywhere |
| RP-5 | Zero-length find / `prev_zero` | NORMAL vs ZERO_MATCH (regex adds ZERO_AT_END) | `replace.h:255,288,1012,1301,1477,1551`; `regex.h:657,663,697,1122,1128,1197` | two duplicated `prev_zero` loops with slightly different policies | M | Explicit enum in regex; single policy helper in replace |
| RP-6 | Grow/equal/shrink + realloc rebase | SHRINK/EQUAL in-place; GROW_SINGLE; GROW_MULTI_COUNT -> RESERVE -> REBASE -> BUILD | `replace.h:134-143,1557-1644,2091-2099` | **`new_size=*sz+changed*(rplc_len-find_len)` unchecked (`:1607`)**; `rplcat_len` underflow (`:137`); five cached pointers must all be rebased; `mempcpy` aliasing | H | Explicit `RPLC_SHRINK/EQUAL/GROW` enum + rebase helper + checked arithmetic |
| RP-7 | Reserve growth | NOOP -> GROW -> REALLOC -> OK/FAIL | `builder.h:226-270` | same as BU-2 | H | Shared choke-point fix |
| RP-8 | Tri-state returns `1/0/-1`, `count/(size_t)-1` | NO_MATCH / MATCH_OK / ALLOC_FAIL | `replace.h:1260-1272,1470-1485,1599-1615`; `macros.h:505-525` | sentinel overload; PANIC converts to process exit | L | Keep; typedef error codes |
| RP-9 | place/insert/repeat capacity | IN_PLACE_OVERWRITE vs EXTEND | `replace.h:78-83,104-112,1994-2008,2088-2099` | unchecked `at+src_len`, `*sz+src_len+1` overflow; only repeat has a guard | M | Keep; apply checked arithmetic |
| PG-1 | Lexer `at_line_start`, line/col | BOL vs IN_LINE; whitespace/splice/newline transitions | `scripts/parser/util.c:272-467` | block comment leaves `at_line_start` unchanged across newlines -> `#` after multi-line comment not recognized; line comment clears it | M | Explicit `LEX_BOL/LEX_CODE` + comment-as-whitespace rule |
| PG-2 | Token-kind trivia duality | COMMENT/PP skipped by most consumers, significant in namespace scan | `jstrgen.h:61-70`; `parser.c:78-103,340,427,454`; `emit.c:331,1062` | `#ifdef` never gates wrapper generation; STRING/CHAR kinds never consumed | L-M | Keep enum; add `skip_trivia` parameter |
| PG-3 | Literal scanner (quote/escape/splice) | OPEN -> ESCAPED -> CLOSED / UNTERMINATED | `util.c:414-448`; duplicate in `emit.c:985-1005` | namespace scanner ignores splices -> inconsistent renaming | L | Share one helper |
| PG-4 | Comment scanners | line/block; unterminated block silently to EOF | `util.c:332-370`; `emit.c:974-984` | trailing `*` divergence; no diagnostic | L | Consolidate; emit diagnostic |
| PG-5 | PP directive capture | HASH -> BODY -> newline -> PP token | `util.c:307-329,477-521` | no real conditional-compilation stack; `\r` handling inconsistent | L-M | Keep for now (see PG-7) |
| PG-6 | Brace/paren `depth` counters | open -> depth++ -> balanced at 0 -> JP_NPOS | `parser.c:105-127,285-299,395-404`; `emit.c:783-795` | stray closer makes depth negative -> wrong early match; four reimplementations | M | Guard `depth>0`; one shared helper |
| PG-7 | `jp_parse_function` phases + attr classifiers | LEAD -> (EARLY_EXIT / TYPE_SKIP / DECLARATOR_SCAN / BODY / PROTO) -> TRAILING_PP | `parser.c:318-533`, `emit.c:498-511`; `jstrgen.h:119-129` | **no `#if` stack** -> wrappers emitted for excluded code; `saw_pp` only handles closing directives; `JP_STARTS` prefix matching misclassifies e.g. `JSTR_FUNCTIONAL` as annotation; `found_body` + unmatched `{` loses subsequent items | M-H | Explicit phase enum + real PP stack; word-exact attr matching |
| PG-8 | Parameter flags (`is_ptr`, `is_const`, `has_size_t`, `is_variadic`) | token-order state for `const` before/after `*`; function-pointer detection | `parser.c:148-203,217-299`; `jstrgen.h:92-100` | negative depth; `char const *` treated non-const; misses `(*const cb)` / `(**cb)` | L-M | Keep; guard depth, extend patterns |
| PG-9 | Codegen `has_pass1/has_pass2/has_pass2w1` | SCAN -> PASS1 -> PASS2 -> ASSEMBLE -> cleanup | `emit.c:739-749,751-940` | `end<pos` skip silent; `jp_names_add` failures ignored | L | Already explicit; add error checks |
| PG-10 | Pass1 rewrite (`replaced`, `found`, `buf_idx`, goto) | ELIGIBILITY -> SCAN_PARAMS -> LEN_SUFFIX/BARE_SZ -> EMIT/NOOP | `emit.c:471-600` | `replaced=1` means "saw candidate", not "did rewrite" -> wrapper with `_len` removed but nothing replaced | M | Split flags; remove goto |
| PG-11 | Pass2 return-shape/annotation (`has_data`, `returns_end_ptr`, etc.) | ELIGIBILITY -> NAME_COLLISION -> RETURN_SHAPE -> REWRITE -> ANNOT_FIXUP -> EMIT | `emit.c:611-733,400-419,141-166` | `JP_CONTAINS(name,"_p_")` and suffix heuristics on `sz`/`cap` can misclassify | M | Explicit return-shape enum; token-based checks |
| PG-12 | Namespace scan / `#undef` collection | SCAN plus comment/literal/identifier sub-machines -> name set | `emit.c:944-1094` | prefix-based `JSTR` ignore over-broad; duplicate scanners; appends unchecked | L-M | Share helpers; check returns |
| PG-13 | Buffer/arena growth | NOOP -> GROW -> REALLOC -> COMMIT; arena bump | `util.c:26-52,148-172,206-227`; `emit.c:205-224` | `jp_tokens_push`/`jp_names_add` double unchecked (unlike `jp_buf_reserve`) | L | Keep; add overflow guards |
| PG-14 | gen-ninja `@@` var parse | READ_LINE -> KEY/VALUE -> SCALAR/WORDS -> validate -> emit | `scripts/gen-ninja:68-128,211-229,275-370` | duplicate `words()` definition; multiple `@@` silently truncates | L | Keep; remove duplicate |

---

## 2. Highest-risk findings (verified directly)

1. **`regex.h:1105,1136`** — `regmatch_t rm[10]` with caller-controlled `nmatch` forwarded to `jstr_re_exec_len` -> stack overflow for `nmatch>10`. Public backref APIs expose `nmatch` (`regex.h:1361,1391`), so this is reachable, not theoretical.
2. **`io.h:1657-1658`** — `dirpath = memrchr(...)`, then `end = dirpath + dirpath_len`; after `*++dirpath`, `end - dirpath` is one less than the basename length, and the arithmetic happens before the NULL check. Direct OOB read.
3. **`io.h:1182,1217`** — `goto do_fn` has no matching label and `JSTR_IO_FTW_STATE_NS` is undefined anywhere; currently masked because `macros.h` is included before `<dirent.h>` so `JSTR_HAVE_DIRENT_D_TYPE=0`. Any user including `<dirent.h>` first breaks the build.
4. **`builder.h:293-299`** — `*cap = new_cap` before `realloc`; failure leaves `data==NULL && cap>0` or `cap > actual allocation` (the warning at `:285-286` admits it). Later writes go OOB.
5. **`builder.h:72-77`** — `jstr_at` debug macro parses as `(cond ? data+i : assert(...)), data` — the index is discarded in every `JSTR_DEBUG=1` build.
6. **`internal/simd.h:852`** — `memcpy(&nv, ne, ne_len)` into a single vector; only the public caller guards `ne_len<=VEC_SIZE` (`string.h:850`). Internal misuse overflows the stack and gives partial verification.
7. **`replace.h:1014,1305,925`** — `*sz - start_idx` / `JSTR_DIFF(end, i.src_e)` / `JSTR_INTERNAL_INPLACE_INIT(s+start_idx)` with `start_idx>sz` -> unsigned underflow feeding `memmem`/`memmove` lengths.
8. **`regex.h:539`** — `JSTR_RE_EF_STARTEND` used unconditionally though defined only under `REG_STARTEND` (`regex.h:41-43`) -> compile failure on platforms without it; `_len` APIs also lose their bound there.
9. **`io.h:974`** — short first `read()` treated as EOF; pipes/terminals can deliver partial input -> silent data loss.
10. **`string.h:1971-2003` / `simd.h:541-546`** — `jstr_countchr(s, c, 0)` diverges between SIMD and scalar and reads past the terminator.

---

## 3. Race and reentrancy summary

There are **no mutable globals** in the library core — nearly all of these machines are per-call stack state, so independent calls are thread-safe. The real hazards are:

- **Shared mutable caller objects**: concurrent mutation of one `jstr_ty`, `jstr_re_ty`, `jstr_twoway_ty`, `pmatch`, or FTW `data` is a data race (no locks or atomics anywhere).
- **Stale cached pointers after realloc**: builder `foreach`/`start/end`, regex `rplc`/template pointers (`regex.h:1161-1165`), replace `first/last/end` (`replace.h:1616-1625`).
- **Process-global error paths**: `JSTR_PANIC` turns any allocation/regex error into `stderr` output plus `exit()` (`macros.h:505-525`, `regex.h:110-115`) — not async-signal-safe; combined with `JSTR_FUNC_PURE` on `re_match*` (RE-8) this is UB.
- **Sanitizer suppression**: `JSTR_ATTR_NO_SANITIZE_ADDRESS/THREAD` on musl word loops and SIMD scans (`internal/musl/stdstring.h:29-31` etc., `simd.h:790-791`, `string.h:1971-1973`) hides genuine races/OOB at page boundaries.
- **Environment/cwd**: `getenv("HOME")` (`io.h:851-858`) races with `setenv`; `chdir` during a path-based FTW walk (this build has `USE_ATFILE=0`) breaks traversal.

---

## 4. Explicit state machine vs. keep conditionals

**Worth making explicit** (state is complex, hidden, or duplicated):

- RE-1 regex lifecycle (enum + `JSTR_RE_INIT`)
- RE-5/RE-6 and RP-1/RP-5 — one shared in-place iterator with named `scan`, `advance`, `handle_zero`, `ensure_capacity`, `rebase`, `commit` transitions
- IO-1/IO-2/IO-4 — one typed FTW result enum (`NEXT/RECURSE/SKIP/STOP/ERROR`) with single dispatch
- SS-6/SS-7 — compiled-state tag and matched comp/exec thresholds
- BU-4/PG-7 — the format parser and declaration parser already have phases; add the missing width state and preprocessor condition stack
- PG-10/PG-11 — split ambiguous flags and encode return shape as an enum

**Keep as simple conditionals** (state is small, local, and well-guarded):

- BU-1/2/3/5/6 — fix invariants, arithmetic, and macro hygiene rather than adding an enum FSM
- RE-2/3/4/7, IO-5/6/7/9/10, SS-1/2/3/4/5/8/10/11/12/13, RP-2/3/8/9, PG-2/3/4/5/8/9/12/13/14
- The musl Two-Way `_comp/_exec` and SIMD mask loops are compact implementations of proven algorithms; an FSM layer would add indirection without removing the actual failure modes (arithmetic overflow, allocation-failure consistency, stale pointers).

**Cross-cutting prerequisites regardless of model choice**: transactional `reserveexactalways`, checked arithmetic at all size/length computations, one shared `start_idx` range guard, and a single debug invariant helper for `jstr_ty`.

Priority fix set: clamp `nmatch` to `rm[10]` (`regex.h:1105`), fix `io.h:1657-1658`, make `reserveexactalways` atomic (`builder.h:293`), fix `jstr_at` (`builder.h:73`), add the SIMD memmem precondition (`simd.h:852`), and unify the FTW action/error dispatch (`io.h:1436-1507`).

---

## 5. Status

This document records findings only. No source files were changed. Awaiting a decision on which items to address and whether to introduce explicit state machines for the recommended cases.
