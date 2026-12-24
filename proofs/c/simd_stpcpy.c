/* CBMC harness for jstr_internal_simd_stpcpy (include/internal/simd.h:152).
 *
 * Reached under JSTR_TEST from jstr_stpcpy (include/string.h:357); this host is
 * AVX2, so VEC_SIZE == 32. src has VEC_SIZE bytes of trailing padding for the
 * documented over-read of the vector holding the NUL. dst is EXACT-size
 * (n + 1 bytes): the helper stores a full vector only when that vector has no
 * NUL, so --bounds-check proves it never writes past the terminator, in
 * either the aligned or the unaligned store branch.
 *
 * For a nondeterministic length 0..2*VEC_SIZE, contents (embedded NULs, high
 * bytes): the returned pointer is dst + n, dst[0..n] equals src[0..n], and dst
 * is fully written (no untouched byte inside dst).
 *
 * Build:
 *   cc -std=c99 -march=native -E -iquote include proofs/c/simd_stpcpy.c -o /tmp/simd_stpcpy.i
 *   cbmc --function main --bounds-check --pointer-check --signed-overflow-check \
 *     --unsigned-overflow-check --unwind 70 --unwinding-assertions /tmp/simd_stpcpy.i
 */
#include "cprover_stubs.h"
#include "macros.h"
#include "struct.h"
#define JSTR_TEST 1
#define JSTR_IMPLEMENTATION 1
#include "string.h"

#define NMAX (2 * VEC_SIZE)

extern size_t nondet_size_t(void);

int
main(void)
{
	size_t n = nondet_size_t();
	__CPROVER_assume(n <= NMAX);

	char *src = malloc(n + 1 + VEC_SIZE);
	__CPROVER_assume(src != NULL);
	src[n] = '\0';

	char *dst = malloc(n + 1);
	__CPROVER_assume(dst != NULL);

	char *r = jstr_internal_simd_stpcpy(dst, src);

	__CPROVER_assert(r == dst + n, "returns pointer to written NUL");
	for (size_t i = 0; i <= n; ++i)
		__CPROVER_assert(dst[i] == src[i], "copied prefix and NUL");

	free(src);
	free(dst);
	return 0;
}
