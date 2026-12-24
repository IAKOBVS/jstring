/* CBMC harness for jstr_internal_simd_memrchr (include/internal/simd.h:710).
 *
 * Reached under JSTR_TEST from jstr_memrchr (include/string.h:121); this host
 * is AVX2, so VEC_SIZE == 32. Unlike the forward helpers, memrchr is documented
 * to load only full vectors inside [s, s+n), so the buffer is an EXACT-size
 * malloc object: --bounds-check/--pointer-check prove there is no over-read at
 * either end, not merely that an over-read stays in padding.
 *
 * For a nondeterministic length 0..2*VEC_SIZE, contents (embedded NULs, high
 * bytes) and c, the result must equal a scalar reference memrchr.
 *
 * Build:
 *   cc -std=c99 -march=native -E -iquote include proofs/c/simd_memrchr.c -o /tmp/simd_memrchr.i
 *   cbmc --function main --bounds-check --pointer-check --signed-overflow-check \
 *     --unsigned-overflow-check --unwind 70 --unwinding-assertions /tmp/simd_memrchr.i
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

	char *s = malloc(n ? n : 1);
	__CPROVER_assume(s != NULL);

	void *r = jstr_internal_simd_memrchr(s, c, n);

	void *ref = NULL;
	for (size_t i = n; i-- > 0;) {
		if ((unsigned char)s[i] == (unsigned char)c) {
			ref = s + i;
			break;
		}
	}
	__CPROVER_assert(r == ref, "matches scalar memrchr");

	free(s);
	return 0;
}
