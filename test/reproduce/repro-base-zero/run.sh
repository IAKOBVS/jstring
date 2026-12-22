#!/bin/sh
# Reproduce jstr_ulltoa_p() with base 0 (division by zero) and base 1
# (non-terminating digit loop), and check the debug assertion that now
# rejects both. Test-only: compiles the real source header with
# ASan+UBSan into a temporary directory; nothing in the repo is written.
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")/../../.." && pwd)
work=$(mktemp -d "${TMPDIR:-/tmp}/repro-base-zero.XXXXXX")
trap 'rm -rf "$work"' EXIT INT TERM

# Flags mirror the repo's ASan+UBSan suite (scripts/test-asan-ubsan), plus
# -DENABLE_ASSERTS so the documented base contract is enforced.
cc -std=c99 -O1 -g -fno-omit-frame-pointer \
	-fsanitize=address,undefined \
	-fno-sanitize=object-size,alignment -fno-sanitize-recover=all \
	-DENABLE_ASSERTS \
	-iquote "$root/include" \
	"$root/test/reproduce/repro-base-zero/repro.c" -o "$work/repro"

fails=0
# check NAME EXPECTED_STATUS(ok|fail) EXPECTED_TEXT [ARGS...]
check() {
	name=$1
	want=$2
	text=$3
	shift 3
	if out=$(ASAN_OPTIONS=detect_leaks=0 "$work/repro" "$@" 2>&1); then
		status=ok
		code=0
	else
		code=$?
		status=fail
	fi
	printf '%s\n' "$out" | sed 's/^/    /'
	if [ "$status" != "$want" ]; then
		echo "FAIL: $name: status $status (exit $code), expected $want"
		fails=$((fails + 1))
	elif [ -n "$text" ] && ! printf '%s\n' "$out" | grep -qF -- "$text"; then
		echo "FAIL: $name: output does not contain \"$text\""
		fails=$((fails + 1))
	else
		echo "OK:   $name (exit $code)"
	fi
	echo
}

# Each case runs in its own child process; the assertion aborts that child
# (SIGABRT) and the shell records the failure, so the crash is contained.
echo "== base 0: expected debug assertion =="
check "base 0" fail "jstr_ulltoa_p: base must be in [2, 36]" 0 12345

echo "== base 1, number 12345: expected debug assertion =="
check "base 1" fail "jstr_ulltoa_p: base must be in [2, 36]" 1 12345

echo "== base 1, number 0: expected debug assertion =="
check "base 1, number 0" fail "jstr_ulltoa_p: base must be in [2, 36]" 1 0

echo "== in-contract controls =="
check "base 2" ok 'result: "11000000111001"' 2 12345
check "base 8" ok 'result: "30071"' 8 12345
check "base 10" ok 'result: "12345"' 10 12345
check "base 16" ok 'result: "3039"' 16 12345
check "base 36" ok 'result: "9ix"' 36 12345

if [ "$fails" -ne 0 ]; then
	echo "$fails case(s) did not match the documented behaviour"
	exit 1
fi
echo "all cases matched"
