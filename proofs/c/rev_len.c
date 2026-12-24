/* CBMC harness for jstr_rev_len (include/string.h:2525).
 *
 * Exact-size heap buffer of nondeterministic contents and size <= 8 (SZ_MAX;
 * a sz <= 64 run with --unwind 70 did not finish in the 180 s budget):
 *  - reversing twice is the identity (involution);
 *  - after one reversal s[i] == copy[sz - 1 - i];
 *  - sz == 0 is a no-op: a 1-byte buffer is left untouched (the function
 *    returns before computing s + sz - 1, so no pointer arithmetic underflow).
 * --bounds-check/--pointer-check prove every access stays in the object.
 *
 * Build:
 *   cc -std=c99 -E -iquote include proofs/c/rev_len.c -o /tmp/rev_len.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 12 /tmp/rev_len.i
 */
#include "cprover_stubs.h"
#include "macros.h"
#include "struct.h"
#define JSTR_IMPLEMENTATION 1
#include "string.h"

#define SZ_MAX 8

extern size_t nondet_size_t(void);
extern char nondet_char(void);

int
main(void)
{
	size_t sz = nondet_size_t();
	__CPROVER_assume(sz <= SZ_MAX);
	char *s = malloc(sz ? sz : 1);
	__CPROVER_assume(s != NULL);
	for (size_t i = 0; i < sz; ++i)
		s[i] = nondet_char();
	char *copy = malloc(sz ? sz : 1);
	__CPROVER_assume(copy != NULL);
	for (size_t i = 0; i < sz; ++i)
		copy[i] = s[i];

	jstr_rev_len(s, sz);
	for (size_t i = 0; i < sz; ++i)
		__CPROVER_assert(s[i] == copy[sz - 1 - i], "reverse");
	jstr_rev_len(s, sz);
	for (size_t i = 0; i < sz; ++i)
		__CPROVER_assert(s[i] == copy[i], "involution");

	char one = nondet_char();
	char *z = malloc(1);
	__CPROVER_assume(z != NULL);
	z[0] = one;
	jstr_rev_len(z, 0);
	__CPROVER_assert(z[0] == one, "zero length is a no-op");

	free(s);
	free(copy);
	free(z);
	return 0;
}
