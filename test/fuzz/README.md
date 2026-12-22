# api-oob fuzz harness

`api-oob.c` is a libFuzzer-style, coverage-guided harness for the public API
surface most prone to out-of-bounds access:

| Target | Public name | Location |
|---|---|---|
| fixed-string replace | `jstr_rplc_len` / `jstr_rplcn_len` | `include/replace.h:2539`, `:2632` |
| regex replace | `jstr_re_rplcn_len_exec` | `include/regex.h:1980` |
| reverse | `jstr_rev_len` | `include/string.h:2525` |
| bounded search | `jstr_strstrnul_len` | `include/string.h:1215` |
| builder append/assign | `jstr_append_len` / `jstr_assign_len` | `include/builder.h:701`, `:1052` |

The brief names the first two `jstr_replace`/`jstr_re_replace`; those symbols
do not exist, so the harness uses the actual public names above.

It lives in `test/fuzz/`, not `test/unit/fuzz/`, on purpose:
`scripts/test` auto-discovers `test/{unit,integration}/**/*.c`, so anything
under those trees would join the default build. Nothing here is built unless
you invoke it explicitly.

## Input format

Byte 0 selects the operation (`op % 5`). Each operation then reads
length-prefixed slices (a length byte modulo the cap, then that many bytes),
so every input is a valid test and mutations explore the parameter space
instead of breaking a parser.

- 0 reverse: one slice; checks element-wise reversal, that bytes past the
  length are untouched, and that reversing twice restores the input.
- 1 bounded search: haystack + needle; differential against a local
  `ref_memmem`; asserts the result is never NULL, is in `[hs, hs+hl]`, and is
  `hs+hl` exactly when not found.
- 2 builder: up to four append/assign operations; checks `sz < cap`,
  NUL-termination and contents against a plain reference buffer.
- 3 replace: `jstr_rplc_len` against a first-occurrence reference, then
  `jstr_rplcn_len` with an invariant-only check (`ret <= n`, `sz == strlen`,
  `cap > sz`, terminator) to drive the 125-line in-place/growth core under
  ASan. Inputs for the replace family are mapped to NUL-free bytes because
  the API contract requires NUL-terminated strings.
- 4 regex replace: six fixed extended patterns (none matches the empty
  string) plus a literal replacement and `n` in `[0,5]`; the oracle is a
  search loop over `jstr_re_search_len` that rebuilds the expected string, so
  matcher semantics are shared while the replacement bookkeeping is
  independent.

## Seeds

The built-in seeds mirror existing unit cases (`test/unit/string/jstr_rev_len`,
`.../jstr_strstrnul_len`, `test/unit/builder/jstr_append_len`,
`.../jstr_assign_len`, `test/unit/replace`, `test/unit/regex`,
`test/unit/fuzz/replace-substr`). They are compiled into the binary and the
default standalone run executes them before any random input. To export them
as a libFuzzer corpus:

```sh
mkdir -p /tmp/corpus && build/fuzz-api-oob --dump-seeds /tmp/corpus
```

## Build and run

Standalone, ASan-instrumented, with the library implementation compiled in
(one small TU per module, mirroring `scripts/coverage`):

```sh
R=$PWD
D=/tmp/jstr-fuzz && rm -rf "$D" && mkdir -p "$D"
for h in ctype stdstring string replace regex builder itoa; do
  printf '#define JSTR_IMPLEMENTATION 1\n#include "%s.h"\n' "$h" > "$D/impl_$h.c"
  gcc -O1 -g -std=c99 -D_XOPEN_SOURCE=700 -DJSTR_IMPLEMENTATION=1 \
    -fsanitize=address -I build/include/jstr -c "$D/impl_$h.c" -o "$D/impl_$h.o"
done
gcc -O1 -g -std=c99 -D_XOPEN_SOURCE=700 -DJSTR_DECL_ONLY \
  -include build/include/jstr/jstr.h -iquote build/include/jstr \
  -fsanitize=address -c test/fuzz/api-oob.c -o "$D/api-oob.o"
gcc -fsanitize=address "$D"/*.o -o "$D/api-oob"
"$D/api-oob" --iterations 50000        # seeds + 50k mutated inputs
```

libFuzzer, linking the shared library (faster to build; library code itself
is not ASan-instrumented, so combine with the recipe above when hunting
inside jstring):

```sh
clang -std=c99 -O1 -g -D_XOPEN_SOURCE=700 -DFUZZ_LIBFUZZER \
  -DJSTR_DECL_ONLY -include build/include/jstr/jstr.h \
  -iquote build/include/jstr -fsanitize=fuzzer,address \
  -o build/fuzz-api-oob test/fuzz/api-oob.c \
  -Lbuild/lib -ljstr -Wl,-rpath,"$PWD/build/lib"
mkdir -p /tmp/corpus   # seed it with --dump-seeds from the standalone build
build/fuzz-api-oob /tmp/corpus -max_total_time=60
```

## Coverage

Measured with gcov (`--coverage`, `-O0`, `-fno-inline`) over the
module-per-TU build above. *before* = unit-derived seeds only; *after* =
seeds + 5000 mutated inputs. Percentages are lines executed / branches taken
at least once.

| Function | lines before | lines after | branch taken before -> after |
|---|---|---|---|
| `jstr_rev_len` | 100% (8) | 100% (8) | 100% (4) -> 100% (4) |
| `jstr_strstrnul_len` | 100% (2) | 100% (2) | n/a |
| `jstr_memmemnul` | 100% (3) | 100% (3) | 100% (2) -> 100% (2) |
| `jstr_rplc_len` | 100% (2) | 100% (2) | n/a |
| `jstr_rplc_len_from_exec` | 81.82% (11) | 90.91% (11) | 75% (8) -> 87.5% (8) |
| `jstr_rplcn_len_from_exec` | 0% (125) | 82.4% (125) | 0% (74) -> 52.7% (74) |
| `jstr_re_rplcn_len_exec` | 100% (2) | 100% (2) | n/a |
| `jstr_internal_re_rplcn_backref_len_from_exec` | 41.46% (82 br) | 59.76% (82 br) | noisy, see below |
| `jstr_append_len` | 83.33% (6) | 83.33% (6) | 50% (8) -> 50% (8) |
| `jstr_assign_len` | 83.33% (6) | 83.33% (6) | 50% (8) -> 50% (8) |
| `jstr_reserve` | 100% (5) | 100% (5) | 100% (2) -> 100% (2) |
| `jstr_reservealways` | 66.67% (12) | 83.33% (12) | 33.3% (6) -> 66.7% (6) |

Reproduce:

```sh
D=/tmp/jstr-cov && rm -rf "$D" && mkdir -p "$D/src" "$D/obj"
for f in include/*.h; do b=$(basename "$f"); case $b in
  struct.h|macros.h|macros-arch.h|macros-os.h|pointer-arith.h|config.h|jstr.h) ;;;
  *) printf '#define JSTR_IMPLEMENTATION 1\n#include "%s"\n' "$PWD/$f" > "$D/src/${b%.h}.c";; esac; done
for c in "$D"/src/*.c; do gcc -O0 -g -fno-inline -fPIC --coverage -std=c99 \
  -D_XOPEN_SOURCE=700 -DJSTR_IMPLEMENTATION=1 -c "$c" -o "$D/obj/$(basename "$c" .c).o"; done
gcc -O0 -g --coverage -std=c99 -D_XOPEN_SOURCE=700 -DJSTR_DECL_ONLY \
  -include build/include/jstr/jstr.h -iquote build/include/jstr \
  -c test/fuzz/api-oob.c -o "$D/obj/harness.o"
gcc --coverage "$D"/obj/*.o -o "$D/api-oob-cov"
cd "$D/obj" && "$D/api-oob-cov" --iterations 5000
gcov -f -b -c string.gcno replace.gcno regex.gcno builder.gcno
```

### Remaining arms

- `replace.h:2132`, `:2280`, `:2286`, `:2293`, `:2298` - allocation/overflow
  failure returns. *Harness-limited*: needs `JSTR_ALLOCFAIL=1`
  (`.coverage` supports it) or `SIZE_MAX`-scale lengths.
- `replace.h:2241` - `find_len == 1 && rplc_len == 1` fast path.
  *Under-sampled*: bias the generator toward 1-byte needles/replacements.
- `replace.h:2254-2262` - multi-match shrink path with `rplc_len <= find_len`.
  *Under-sampled*: needs a needle that occurs repeatedly.
- `builder.h:707`, `:1057`, `:262`, `:267` - reserve/realloc failure returns.
  *Harness-limited*: `JSTR_ALLOCFAIL=1`.
- `jstr_internal_re_rplcn_backref_len_from_exec` line percentages vary
  between gcov runs (100%, 72.8%, 118.5%) because the same function is
  inlined into several instances and gcov merges them by name. *Artifact*,
  not a coverage signal; use the branch-taken figure or LCOV for this one.
