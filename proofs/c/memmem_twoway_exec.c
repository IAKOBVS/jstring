/* CBMC harness for the Two-Way matching step
 * (jstr_internal_memmem_musl_exec, include/internal/musl/twoway.h:180), the
 * matcher behind jstr_memmem_exec for needle_len > JSTR_TWOWAY_MEMMEM_THRES.
 *
 * The needle is CONCRETE per run (NE_LEN, NE_PERIOD compile-time knobs,
 * ne[i] = 'a' + i % NE_PERIOD) and precompiled with the _comp entry point, so
 * the 256-entry shift table holds constants. The haystack CONTENTS are
 * nondeterministic and live in an exact-size malloc object, so
 * --bounds-check/--pointer-check prove every read stays inside [0, hs_len).
 * hs_len is nondeterministic up to HS_MAX, or fixed per run with HS_LEN (a
 * constant-size malloc) when the symbolic length makes the formula too large.
 *
 * Asserted: the result is NULL or in [hs, hs + hs_len - ne_len]; when
 * non-NULL the needle matches there and no earlier offset matches; NULL
 * implies no occurrence.
 *
 * Build:
 *   cc -std=c99 -E -iquote include proofs/c/memmem_twoway_exec.c -DNE_LEN=5 -DNE_PERIOD=2 -o /tmp/tw_exec.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 24 /tmp/tw_exec.i
 *
 * With a fixed length:
 *   cc -std=c99 -E -iquote include proofs/c/memmem_twoway_exec.c -DNE_LEN=5 -DNE_PERIOD=2 -DHS_LEN=6 -o /tmp/tw_exec5.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 7 --slice-formula /tmp/tw_exec5.i
 */
#include "cprover_stubs.h"
#include "macros.h"

#define JSTR_IMPLEMENTATION 1
#define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_memmem_musl
#include "internal/musl/twoway.h"

#ifndef NE_LEN
#	define NE_LEN 5
#endif
#ifndef NE_PERIOD
#	define NE_PERIOD 2
#endif
#ifndef HS_MAX
#	define HS_MAX 8
#endif

extern size_t nondet_size_t(void);
extern char nondet_char(void);

int
main(void)
{
	unsigned char ne[NE_LEN];
	for (size_t i = 0; i < NE_LEN; ++i)
		ne[i] = (unsigned char)('a' + i % NE_PERIOD);

	jstr_internal_twoway_ty t;
	jstr_internal_memmem_musl_comp(&t, ne, NE_LEN);

#ifdef HS_LEN
	size_t hs_len = HS_LEN; /* constant-size malloc; contents stay nondet */
#else
	size_t hs_len = nondet_size_t();
	__CPROVER_assume(hs_len <= HS_MAX);
#endif
	__CPROVER_assume(hs_len >= NE_LEN);
	char *hs = malloc(hs_len);
	__CPROVER_assume(hs != NULL);
	for (size_t i = 0; i < hs_len; ++i)
		hs[i] = nondet_char();

	char *r = (char *)jstr_internal_memmem_musl_exec(&t, (const unsigned char *)hs, hs_len, ne, NE_LEN);

	__CPROVER_assert(r == NULL || (r >= hs && r + NE_LEN <= hs + hs_len), "result in range");
	if (r != NULL) {
		size_t off = (size_t)(r - hs);
		for (size_t i = 0; i < NE_LEN; ++i)
			__CPROVER_assert(r[i] == (char)ne[i], "needle matches at result");
		for (size_t i = 0; i < off; ++i) {
			_Bool eq = 1;
			for (size_t j = 0; j < NE_LEN; ++j)
				eq = eq && (hs[i + j] == (char)ne[j]);
			__CPROVER_assert(!eq, "no earlier occurrence");
		}
	} else {
		for (size_t i = 0; i + NE_LEN <= hs_len; ++i) {
			_Bool eq = 1;
			for (size_t j = 0; j < NE_LEN; ++j)
				eq = eq && (hs[i + j] == (char)ne[j]);
			__CPROVER_assert(!eq, "NULL implies no occurrence");
		}
	}

	free(hs);
	return 0;
}
