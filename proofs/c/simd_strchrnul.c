/* CBMC harness for jstr_internal_simd_strchrnul (include/internal/simd.h:394).
 *
 * Reached under JSTR_TEST from jstr_strchrnul (include/string.h:59); this host
 * is AVX2, so VEC_SIZE == 32 (concrete via -march=native on the host).
 *
 * Padded buffer: VEC_SIZE bytes before the logical string and VEC_SIZE after
 * the terminating NUL, so the documented in-page over-reads (the aligned-down
 * first load and the tail of the vector holding the NUL) stay inside the
 * object. --bounds-check/--pointer-check then prove they never leave it. The
 * buffer is an uninitialised local (nondeterministic in CBMC), so padding,
 * embedded NULs and high bytes are all explored; only s[n] = 0 is fixed.
 *
 * For a nondeterministic length 0..2*VEC_SIZE, contents and c, the result must
 * equal a scalar reference strchrnul.
 *
 * Build:
 *   cc -std=c99 -march=native -E -iquote include proofs/c/simd_strchrnul.c -o /tmp/simd_strchrnul.i
 *   cbmc --function main --bounds-check --pointer-check --signed-overflow-check \
 *     --unsigned-overflow-check --unwind 70 --unwinding-assertions /tmp/simd_strchrnul.i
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

	char raw[VEC_SIZE + NMAX + 1 + VEC_SIZE];
	char *s = raw + VEC_SIZE;
	s[n] = '\0';

	char *r = jstr_internal_simd_strchrnul(s, c);

	size_t ref = 0;
	while (ref < n && s[ref] != '\0' && (unsigned char)s[ref] != (unsigned char)c)
		++ref;
	__CPROVER_assert(r == s + ref, "matches scalar strchrnul");
	__CPROVER_assert(*r == '\0' || (unsigned char)*r == (unsigned char)c,
	                 "result is c or NUL");

	return 0;
}
