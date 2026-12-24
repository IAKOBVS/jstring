/* CBMC harness for the Two-Way preprocessing step
 * (jstr_internal_memmem_musl_comp, include/internal/musl/twoway.h:58).
 *
 * The needle is CONCRETE per run: NE_LEN and NE_PERIOD are compile-time knobs
 * (ne[i] = 'a' + i % NE_PERIOD), so the 256-entry shift table is indexed by
 * constants and the maximal-suffix loops are fully determined. The state t is
 * a CBMC-allocated object, so --bounds-check proves every write goes into
 * t.u._t._shift[0..255] / _byteset / scalar fields.
 *
 * Asserted: needle_len == NE_LEN; for every needle byte, _shift[c] is one past
 * its last occurrence; _byteset has the bit of every needle byte; the maximal
 * suffix and global period are within [0, NE_LEN].
 *
 * Build:
 *   cc -std=c99 -E -iquote include proofs/c/memmem_twoway_comp.c -DNE_LEN=8 -DNE_PERIOD=2 -o /tmp/tw_comp.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 24 /tmp/tw_comp.i
 */
#include "cprover_stubs.h"
#include "macros.h"

#define JSTR_IMPLEMENTATION 1
#define JSTR_INTERNAL_MUSL_FUNC_NAME jstr_internal_memmem_musl
#include "internal/musl/twoway.h"

#ifndef NE_LEN
#	define NE_LEN 8
#endif
#ifndef NE_PERIOD
#	define NE_PERIOD 2
#endif

#define BITOP(a, b, op) ((a)[(size_t)(b) / (8 * sizeof *(a))] op(size_t) 1 << ((size_t)(b) % (8 * sizeof *(a))))

int
main(void)
{
	unsigned char ne[NE_LEN];
	for (size_t i = 0; i < NE_LEN; ++i)
		ne[i] = (unsigned char)('a' + i % NE_PERIOD);

	jstr_internal_twoway_ty t;
	jstr_internal_memmem_musl_comp(&t, ne, NE_LEN);

	__CPROVER_assert(t.needle_len == NE_LEN, "needle_len recorded");
	for (size_t i = 0; i < NE_LEN; ++i) {
		size_t last = 0;
		for (size_t j = 0; j < NE_LEN; ++j)
			if (ne[j] == ne[i])
				last = j;
		__CPROVER_assert(t.u._t._shift[ne[i]] == last + 1, "shift is one past last occurrence");
		__CPROVER_assert((t.u._t._byteset[ne[i] / (8 * sizeof(size_t))] >> (ne[i] % (8 * sizeof(size_t)))) & 1,
		                 "byteset bit set");
	}
	__CPROVER_assert(t.u._t._suffix <= NE_LEN, "suffix in range");
	__CPROVER_assert(t.u._t._global_period >= 1 && t.u._t._global_period <= NE_LEN, "period in range");
	return 0;
}
