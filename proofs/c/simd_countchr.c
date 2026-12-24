/* CBMC harness for jstr_internal_simd_countchr (include/internal/simd.h:761).
 *
 * Reached under JSTR_TEST from jstr_countchr (include/string.h:2120); this host
 * is AVX2 with POPCNT, so VEC_SIZE == 32. The buffer is the NUL-terminated
 * string plus VEC_SIZE bytes of trailing padding, so the documented over-read
 * (the vector load holding the NUL) stays inside the malloc object;
 * --bounds-check/--pointer-check prove it never leaves it.
 *
 * For a nondeterministic length 0..2*VEC_SIZE, contents (embedded NULs, high
 * bytes) and c, the count must equal a scalar reference count up to the NUL.
 *
 * Build:
 *   cc -std=c99 -march=native -E -iquote include proofs/c/simd_countchr.c -o /tmp/simd_countchr.i
 *   cbmc --function main --bounds-check --pointer-check --signed-overflow-check \
 *     --unsigned-overflow-check --unwind 70 --unwinding-assertions /tmp/simd_countchr.i
 */
#include "cprover_stubs.h"
#include "macros.h"
#include "struct.h"
#define JSTR_TEST 1
#define JSTR_IMPLEMENTATION 1
#include "string.h"

#define NMAX (2 * VEC_SIZE)

extern size_t nondet_size_t(void);
extern int nondet_int(void);

int
main(void)
{
	size_t n = nondet_size_t();
	__CPROVER_assume(n <= NMAX);
	int c = nondet_int();
	__CPROVER_assume(c >= 0 && c <= 255);

	char *s = malloc(n + 1 + VEC_SIZE);
	__CPROVER_assume(s != NULL);
	s[n] = '\0';

	size_t r = jstr_internal_simd_countchr(s, c);

	size_t ref = 0;
	for (size_t i = 0; s[i] != '\0'; ++i)
		if ((unsigned char)s[i] == (unsigned char)c)
			++ref;
	__CPROVER_assert(r == ref, "matches scalar count");

	free(s);
	return 0;
}
