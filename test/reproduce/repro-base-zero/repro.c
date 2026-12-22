/* SPDX-License-Identifier: MIT */
/* Repro: jstr_ulltoa_p() with an out-of-contract base (0 or 1).
 *
 * Builds the real implementation from the source header include/itoa.h in
 * this translation unit, so UBSan/ASan instrument the library code itself.
 * Usage: repro [base] [number]
 *   With -DENABLE_ASSERTS (as run.sh builds it), base 0 or 1 aborts on the
 *   jstr_ulltoa_p() debug assertion instead of misbehaving. Without it:
 *   base 0            -> division by zero in number % base
 *   base 1, number>0  -> non-terminating loop (number /= 1 is a fixpoint)
 */
#define _XOPEN_SOURCE 700
#define JSTR_IMPLEMENTATION 1
#include "itoa.h"
#include <stdio.h>
#include <stdlib.h>

/* Never called: this repro only uses the unchecked _p primitives, but the
 * implementation of the safe wrappers references jstr_reserve. */
jstr_ret_ty
jstr_reserve(char *restrict *restrict s, size_t *restrict sz, size_t *restrict cap, size_t new_cap)
{
	(void)s;
	(void)sz;
	(void)cap;
	(void)new_cap;
	return JSTR_RET_ERR;
}

int
main(int argc, char **argv)
{
	unsigned int base = (argc > 1) ? (unsigned int)strtoul(argv[1], NULL, 10) : 0;
	unsigned long long number = (argc > 2) ? strtoull(argv[2], NULL, 10) : 12345ULL;
	char buf[128];
	fprintf(stderr, "calling jstr_ulltoa_p(%llu, buf, base=%u)\n", number, base);
	char *end = jstr_ulltoa_p(number, buf, base);
	fprintf(stderr, "result: \"%s\" (end-buf=%td)\n", buf, end - buf);
	return 0;
}
