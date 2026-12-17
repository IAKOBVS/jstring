# jstring

jstring is a C string library which aims to make string manipulation simple and efficient.

## Features:

- fixed string and regex substitution with backreferences: replacing all occurrences is O\(n\)
with O(1) calls to realloc for fixed strings.
- compatible with other string libraries: string functions take a pointer to string, size,
and capacity.
- fast substring matching: for x86-64 and needles that fit in a simd vector, use an O\(n\)
simd implementation of memmem. For longer needles, precompile memmem. Currently, musl's
twoway memmem implementation is used.
- path traversal: ftw\(\) that can take arguments.
- useful return values: string functions suffixed with \*\_p return a pointer to the end
of the processed string (like stpcpy). You are likely going to need the length of the
string you just modified so this will often save an unnecessary strlen.
- reverse versions of standard string functions: memrchr\(\), strrstr\(\), strrspn\(\), strrcspn\(\),
etc.
- standard string functions for non-nul terminated strings: memspn\(\), memcspn\(\),
mempbrk\(\), etc.
- extensions to standard string functions: strnchr\(\), strcasestr\_len\(\).
- string formatting: asprintf\(\) which returns the size of allocation and vsprintfstrlenmax\(\)
which returns the maximum size of allocation needed to store the characters written by vsprintf
including the nul terminator.
- namespacing: the library will only use \[Jj\]\[Ss\]\[Tt\]\[Rr\]\_* prefixed identifiers.

## Installation:

```
./compile && sudo ./install
```

## Usage:

```
#include <jstr/jstr.h>
```

The following headers will need to be explicitly included \(as they rely on POSIX\):

```
#include <jstr/io.h>
#include <jstr/regex.h>
```

## Examples:

https://github.com/IAKOBVS/find-and-replace

https://github.com/IAKOBVS/rarebyte

## Disclaimer:

You must zero-initialize a jstr\_ty string.
```
jstr_ty j = JSTR_INIT;
```

jstr\_tolower\(\) and jstr\_toupper\(\) will not handle EOF correctly. The tolower of
EOF may not equal EOF.

Do not pass a string with embedded NULs to a function that takes a char \*
parameter. char \* implies no embedded NULs. Use ones which takes a void \*.

## Configuration:

You can customize the library by defining certain macros in config.h before
including any header. For example:
```
#define JSTR_USE_UNLOCKED_IO 1
#include <jstr/jstr.h>
```

## Error handling:

A negative number is returned as error. The programmer is expected to check the return value
and handle the error.

When a memory error is encountered, the user is expected to free
all the related resources. Use jstr\_err\(\) to print the error message or jstr\_errdie\(\)
to also exit. When debugging, you may want to define JSTR\_PANIC as 1 to automatically
call jstr\_errdie\(\) on errors.

For regex.h, jstr\_re\_rm\*\(\), jstr\_re\_rplc\*\(\) will return a negative number indicating
the negated value of the regex error code. To print an error message, pass the negation of
the returned error code. This is done so that we can utilize the return value of the function
both as the number of replacements done or as error values.

## Naming conventions

### Functions or macros:
- \*\_mem\*\(\): the string need not be nul-terminated.
- \*\_len\(\): take the length of the string.
- \*str\*\_len\(\): the string passed to this function must be nul-termimated.
The size parameter is only used to potentially save a strlen\(\).
- \*stp\*\(\), \*\_p\(\), \*P\(\): return a pointer to the end of the string.
- \*\_unsafe\(\): assume that there be enough space in the string: the string will
not be grown.
- \*\_from\(\): operate starting from a specified index. The index passed by the user
is assumed to be within bounds.
- \*\_backref\(\): enable backreferences for the replacement string. \0 is interpreted
as referring to the whole matched string.
- \*\_at\(\): return an element of from an array type. When JSTR\_DEBUG is defined as
1, do bounds checking at runtime.
- \*\_chk\*\(\): evaluate to true if the value passed is an error value.
- \*\_err\(\): print an error message.
- \*\_errdie\(\): print an error message and exit\(\).
- namespace\_internal_\*\(\): internal functions.
- NAMESPACE\_INTERNAL_\*\(\): internal macros.
### Headers:
- internal/\*.h: internal headers.

## Scripts:

- compile: run setup checks, generate headers, and build the shared library into `build/`.
- compile-native: build with `-march=native`.
- sanitizers: `scripts/test-asan-ubsan`, `scripts/test-tsan-ubsan`, and `scripts/test-all` build into separate `build-asan-ubsan/` and `build-tsan-ubsan/` directories.
- scripts/test: run all tests (each test is compiled in multiple variants; Ninja is used by default, `--make` opts out). Supports `-j N`, `-k`/`--fail-fast`, `--timeout SECS`, `-v`, and test-name filters (e.g. `./scripts/test test-string`); failing output is saved under `build/test-logs/`. Tests run in private temporary directories, and per-test timings cached in `build/test-times` make repeat runs start the slowest tests first.
- test-check-fail: run all tests, printing only failures.
- bench/bench: compile and run benchmarks in `bench/`; results land in `bench/result-*` (sort with `bench/see`).
- install: copy headers to /usr/local/include/jstr and the library to /usr/local/lib \(requires sudo\).
- install-to: install to a specified directory.
- uninstall: remove installed files \(requires sudo\).
- clean: remove files generated by compile.
- update: update the repository and build.
- fmt: format files.
