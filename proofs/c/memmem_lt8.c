/* CBMC harness for the short-needle memmem kernel
 * (jstr_internal_memmem_lt8, generated from include/internal/musl/strstr-lt8.h
 * and reached from jstr_memmem for 1 <= ne_len <= 4, include/string.h:978-986).
 *
 * The aggregator TU (string.h) was too large for the solver budget (the
 * unreachable Two-Way code still feeds the formula), so the kernel is
 * instantiated directly with the same macros string.h uses
 * (JSTR_INTERNAL_STRSTR234_MEMMEM + FUNC_NAME) and proved in isolation.
 *
 * Both buffers are exact-size malloc objects, so --bounds-check/--pointer-check
 * prove every read stays inside [0, len). Asserted: the result is NULL or in
 * [hs, hs + hs_len - ne_len]; when non-NULL the needle matches there and no
 * earlier offset matches; NULL implies no occurrence.
 *
 * Build:
 *   cc -std=c99 -E -iquote include proofs/c/memmem_lt8.c -o /tmp/memmem_lt8.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 12 /tmp/memmem_lt8.i
 */
#include "cprover_stubs.h"
#include "macros.h"

#define JSTR_INTERNAL_STRSTR234_MEMMEM 1
#define JSTR_INTERNAL_STRSTR234_FUNC_NAME jstr_internal_memmem
#include "internal/musl/strstr-lt8.h"

#define HS_MAX 6
#define NE_MAX 4

extern size_t nondet_size_t(void);
extern char nondet_char(void);

int
main(void)
{
	size_t hs_len = nondet_size_t();
	__CPROVER_assume(hs_len <= HS_MAX);
	char *hs = malloc(hs_len ? hs_len : 1);
	__CPROVER_assume(hs != NULL);
	for (size_t i = 0; i < hs_len; ++i)
		hs[i] = nondet_char();

	size_t ne_len = nondet_size_t();
	__CPROVER_assume(ne_len >= 1 && ne_len <= NE_MAX);
	__CPROVER_assume(hs_len >= ne_len); /* caller invariant: jstr_memmem returns early when hs_len < ne_len */
	char *ne = malloc(ne_len);
	__CPROVER_assume(ne != NULL);
	for (size_t i = 0; i < ne_len; ++i)
		ne[i] = nondet_char();

	char *r = jstr_internal_memmem_lt8((const unsigned char *)hs, hs_len,
	                                   (const unsigned char *)ne, (unsigned int)ne_len);

	__CPROVER_assert(r == NULL || (r >= hs && r + ne_len <= hs + hs_len), "result in range");
	if (r != NULL) {
		size_t off = (size_t)(r - hs);
		for (size_t i = 0; i < ne_len; ++i)
			__CPROVER_assert(r[i] == ne[i], "needle matches at result");
		for (size_t i = 0; i < off; ++i) {
			_Bool eq = 1;
			for (size_t j = 0; j < ne_len; ++j)
				eq = eq && (hs[i + j] == ne[j]);
			__CPROVER_assert(!eq, "no earlier occurrence");
		}
	} else {
		for (size_t i = 0; i + ne_len <= hs_len; ++i) {
			_Bool eq = 1;
			for (size_t j = 0; j < ne_len; ++j)
				eq = eq && (hs[i + j] == ne[j]);
			__CPROVER_assert(!eq, "NULL implies no occurrence");
		}
	}

	free(hs);
	free(ne);
	return 0;
}
