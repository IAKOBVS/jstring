TEST-FIX: Diagnostic of Compile and Execution Speed Bottlenecks in Test Suite
=============================================================================

Overview
--------
This document diagnoses why the `./test` suite takes an extremely long time to compile and run, identifying both compiler-level and runtime-level bottlenecks, and proposes a series of highly effective, concrete solutions to fix them.

---

1. Compilation Bottleneck: GCC's `-fanalyzer` & ASan Interaction
------------------------------------------------------------------
### Problem
- **Path-sensitive Analysis Complexity:** `-fanalyzer` (GCC's static analysis engine) performs path-sensitive interprocedural analysis on control-flow graphs. While valuable for library code, analyzing complex fuzzing/test programs with multiple loops and branches causes exponential complexity.
- **AddressSanitizer (ASan) State Explosion:** `scripts/test` compiles with both `-fanalyzer` and `-fsanitize=address`. ASan injects thousands of instrumentation checks and error paths (assertions, bounds checks, etc.) into the intermediate representation. The static analyzer then tries to trace all these compiler-generated paths, leading to state-space explosion, massive memory consumption, compile times exceeding several minutes per test file, and potential compiler hangs.
- **Redundant Analyzer Passes:** In `scripts/test1`, `-fanalyzer` is used during both the `.o` compilation step (`cc -c ... $args`) and the linking step (`cc ... $args`), causing the analysis engine to execute twice per test variant.
- **Analyzing Tests instead of Library:** Static analysis is designed to find bugs in the production library code, not in the driver test programs. Running `-fanalyzer` on 37+ test files is redundant and highly inefficient.

### Solutions
1. **Remove `-fanalyzer` from test CFLAGS:** Disable `-fanalyzer` for test files. If static analysis is desired, it should be run as a separate linting step on library source files only (or via a dedicated `./analyze` script), not during regular test suite execution.
2. **Separate Compilation and Link Flags:** Do not pass compiler-heavy warnings/analyses (like `-fanalyzer`) to the link step.

---

2. Execution Bottleneck: Combinatorial Explosion in Regex Fuzzing Loops
------------------------------------------------------------------------
### Problem
The regex fuzzing tests in `tests/fuzz-regex.h` (`fuzz_regex_patterns`) use deeply nested loops that result in a massive number of operations per iteration:
- **Operations Per Pattern Iteration:**
  - 3 base operations (`jstr_re_exec_len`, `jstr_re_match_len`, `jstr_re_search_len`)
  - 8 `eflags` combinations × 6 `rm` variants = 48 operations
  - 6 replacements × 8 `eflags` combinations × 6 replace variants = 288 operations
  - 4 backref replacements × 8 `eflags` combinations × 6 backref variants = 192 operations (if pattern has capture)
  - **Total:** 339 to 531 regex operations per pattern, per iteration.
- **Astronomical Iteration Counts:**
  - With all 36 patterns in `test-fuzz-regex.c` and `iter = 50` (fast mode), a single run performs **~955,800 regex operations** (nearly a million).
  - With `iter = 10,000` under slow mode (`JSTR_TEST_SLOW=1`), a single run executes **191,160,000 regex operations** (191 million compiles, executions, and replacements)! Running this sequentially in a single process takes hours or days.

### Solutions
1. **Scale Down Loop Dimensions:** Reduce the combinatorial explosion by sampling combinations instead of performing full Cartesian products:
   - Run fewer `eflags` variants per iteration (e.g., test 2 random combinations instead of all 8).
   - Reduce the number of replacements and backreferences used in fuzzing.
2. **Cap `FITER`/`iter` for Slow Mode:** Clamping `FITER` to a more reasonable maximum (e.g., 500 or 1,000) for slow runs instead of 10,000, ensuring they finish in minutes while still maintaining adequate coverage.

---

3. Redundant Fuzz Test Executions
---------------------------------
### Problem
- **Duplicate Regex Fuzz Runs:** `test-fuzz-regex.c` contains all regex patterns and runs them sequentially. At the same time, `test-fuzz-regex-p0.c`, `test-fuzz-regex-p1.c`, and `test-fuzz-regex-p2.c` contain partitioned subsets of those exact same patterns.
- Because `scripts/test` executes all `tests/*.c` files, the entire unpartitioned suite runs alongside the partitioned suites, executing all regex fuzz tests twice (with `test-fuzz-regex.c` taking the longest as it is sequential).

### Solutions
1. **Exclude `test-fuzz-regex.c` from normal runs:** Remove or rename `test-fuzz-regex.c` so it is not picked up by the glob `tests/*.c`, or modify `scripts/test` to exclude it when the partitioned variants exist.
2. **Ensure Clean Separation:** Keep `test-fuzz-regex.c` solely as a single-file driver for manual fuzzing or LibFuzzer runs, and exclude it from the automated test suite.

---

4. Library Rebuild and Caching Overhead
---------------------------------------
### Problem
- **Full Library Recompile:** Every invocation of `./test` calls `compile`. The `./compile` script starts by running `./clean` which wipes out the `build/` directory completely, forcing all library source files and headers to be regenerated and recompiled from scratch on every run.
- **Cache Invalidation:** Because `scripts/test` deletes non-object files at the end of each run and compiles with dynamic flags, the object file cache in `$TMP_TESTDIR` is often invalidated or has limited performance benefits.

### Solutions
1. **Incremental Compilation:** Modify `./compile` to perform incremental builds (only recompiling changed source files) instead of always doing a full `./clean`.
2. **Avoid Rebuilding when Unnecessary:** Add a check to `./compile` or `./test` to skip rebuilding the shared library if the source files under `include/` have not changed.

---

Summary of Recommended Actionable Fixes
---------------------------------------
1. **In `scripts/test`:**
   - Remove `-fanalyzer` from `CFLAGS` to prevent the compile-time state-space explosion when combined with `-fsanitize=address`.
   - Optionally, create a dedicated `./scripts/analyze` script that runs `cc -fanalyzer` on the *library source files only*, excluding tests.
2. **In `tests/fuzz-regex.h`:**
   - Scale down the number of combinations tested per iteration, or clamp `iter` in `test-fuzz-regex*.c` to a maximum of `1,000` for slow runs.
3. **In `tests/` directory:**
   - Exclude `test-fuzz-regex.c` from regular test runs (leaving only `test-fuzz-regex-p0.c`, `-p1.c`, and `-p2.c` to run in parallel).
