/* CBMC harness for jstr_ulltoa_p (include/itoa.h:125).
 *
 * BUFFER_SZ is 80, comfortably above the 65 bytes needed for a 64-bit value
 * in base 2 (64 digits + NUL). BASE is fixed per run with -DBASE=<b>; a
 * nondeterministic base bit-blasts a variable divider and blows the formula.
 *
 * Build (mirroring the repo's -iquote include scheme):
 *   cc -std=c99 -E -iquote include proofs/c/ulltoa.c -DBASE=10 -o /tmp/ulltoa10.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 70 \
 *        --slice-formula /tmp/ulltoa10.i
 */
#include "cprover_stubs.h"
#include "macros.h"
#include "struct.h"
#define JSTR_IMPLEMENTATION 1
#include "itoa.h"

#ifndef BASE
#	define BASE 10
#endif
#ifndef VALUE_MAX
#	define VALUE_MAX 0xFFFFFFFFFFFFFFFFULL
#endif

#define BUFFER_SZ 80

extern unsigned long long nondet_ull(void);

/* Reference parser: value of the digit string in base b, wrapping like the
 * unsigned C arithmetic the real parser uses. */
static unsigned long long
ref_atou(const char *s, size_t len, unsigned int b)
{
	unsigned long long v = 0;
	for (size_t i = 0; i < len; ++i) {
		unsigned int d = (s[i] >= '0' && s[i] <= '9') ? (unsigned int)(s[i] - '0') : (unsigned int)(s[i] - 'a') + 10;
		v = v * b + d;
	}
	return v;
}

int
main(void)
{
	unsigned long long number = nondet_ull();
	__CPROVER_assume(number <= VALUE_MAX);
	char buf[BUFFER_SZ];
	char *end = jstr_ulltoa_p(number, buf, BASE);
	size_t len = (size_t)(end - buf);

	__CPROVER_assert(end >= buf && end < buf + BUFFER_SZ, "end pointer inside buffer");
	__CPROVER_assert(*end == '\0', "NUL terminated at returned pointer");
	__CPROVER_assert(len >= 1, "at least one digit");

	for (size_t i = 0; i < len; ++i) {
		unsigned int d = (buf[i] >= '0' && buf[i] <= '9') ? (unsigned int)(buf[i] - '0') : (unsigned int)(buf[i] - 'a') + 10;
		__CPROVER_assert(buf[i] >= '0' && buf[i] <= 'z', "digit is alphanumeric");
		__CPROVER_assert(d < BASE, "digit valid for base");
	}

	__CPROVER_assert(ref_atou(buf, len, BASE) == number, "round trip (reference parser)");
#if BASE == 10
	__CPROVER_assert(jstr_atoull_len(buf, len) == number, "round trip (jstr_atoull_len)");
#endif
	return 0;
}
