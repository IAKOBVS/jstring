/* CBMC harness for the Two-Way memmem backend (jstr_internal_memmem_musl,
 * include/internal/musl/twoway.h), used by jstr_memmem for ne_len > 4 in the
 * scalar path (include/string.h:988).
 *
 * Instantiated directly (like memmem_lt8.c) because the string.h aggregator TU
 * is too large for the solver budget. Exact-size malloc buffers; the needle is
 * precompiled with the same _comp entry point jstr_memmem_comp uses.
 *
 * Build:
 *   cc -std=c99 -E -iquote include proofs/c/memmem_twoway.c -o /tmp/memmem_twoway.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 16 /tmp/memmem_twoway.i
 */
#include "cprover_stubs.h"
#include "macros.h"

#define JSTR_IMPLEMENTATION 1
#define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_memmem_musl
#include "internal/musl/twoway.h"

#define HS_MAX 6
#define NE_MAX 6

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
	__CPROVER_assume(hs_len >= ne_len);
	char *ne = malloc(ne_len);
	__CPROVER_assume(ne != NULL);
	for (size_t i = 0; i < ne_len; ++i)
		ne[i] = nondet_char();

	jstr_internal_twoway_ty t;
	jstr_internal_memmem_musl_comp(&t, (const unsigned char *)ne, ne_len);
	char *r = (char *)jstr_internal_memmem_musl_exec(&t, (const unsigned char *)hs, hs_len,
	                                            (const unsigned char *)ne, ne_len);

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
