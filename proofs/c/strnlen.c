/* CBMC harness for jstr_strnlen_loop (include/stdstring.h:349).
 *
 * Two scenarios over an exact-size heap buffer of size <= MAXLEN:
 *  1. no NUL inside the buffer: the scan must consume exactly n bytes and
 *     return n (it must stop because the counter hit 0, not by reading s[n]);
 *  2. arbitrary contents: r <= n, every byte before r is non-NUL, and the scan
 *     stops at a NUL when one is found.
 * --bounds-check/--pointer-check turn any read past the malloc'd object into a
 * failure, so scenario 1 is the out-of-bounds proof.
 *
 * Build:
 *   cc -std=c99 -E -iquote include proofs/c/strnlen.c -o /tmp/strnlen.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 34 /tmp/strnlen.i
 */
#include "cprover_stubs.h"
#include "macros.h"
#include "struct.h"
#define JSTR_IMPLEMENTATION 1
#include "stdstring.h"

#define MAXLEN 32

extern size_t nondet_size_t(void);
extern char nondet_char(void);

int
main(void)
{
	/* Scenario 1: exact-size buffer with no NUL. */
	size_t n = nondet_size_t();
	__CPROVER_assume(n <= MAXLEN);
	char *s = malloc(n ? n : 1);
	__CPROVER_assume(s != NULL);
	for (size_t i = 0; i < n; ++i) {
		s[i] = nondet_char();
		__CPROVER_assume(s[i] != '\0');
	}
	size_t r = jstr_strnlen_loop(s, n);
	__CPROVER_assert(r == n, "no NUL: result is exactly n");
	free(s);

	/* Scenario 2: arbitrary contents. */
	size_t m = nondet_size_t();
	__CPROVER_assume(m >= 1 && m <= MAXLEN);
	char *t = malloc(m);
	__CPROVER_assume(t != NULL);
	for (size_t i = 0; i < m; ++i)
		t[i] = nondet_char();
	size_t q = jstr_strnlen_loop(t, m);
	__CPROVER_assert(q <= m, "result bounded by maxlen");
	for (size_t i = 0; i < q; ++i)
		__CPROVER_assert(t[i] != '\0', "no NUL before result");
	__CPROVER_assert(q == m || t[q] == '\0', "stops at NUL or at maxlen");
	free(t);
	return 0;
}
