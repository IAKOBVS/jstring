/* CBMC harness for jstr_memmem / jstr_memmemnul (include/string.h:966, :1187).
 *
 * The TU is isolated to macros.h + struct.h + string.h (repo -iquote scheme),
 * and the SIMD memmem backend is disabled from the harness so the scalar
 * dispatch (ne_len <= 4 -> memchr + jstr_internal_memmem_lt8, else the musl
 * Two-Way path) is the code under proof.
 *
 * Both buffers are exact-size malloc objects (no NUL terminator), so any read
 * outside [0, len) is a --bounds-check/--pointer-check failure.
 *
 * Asserted:
 *  - the result is NULL or inside [hs, hs + hs_len];
 *  - when non-NULL, the needle matches at the result and no earlier offset
 *    matches (first occurrence), and ne_len == 0 implies the result is hs;
 *  - NULL implies no offset in [0, hs_len - ne_len] matches;
 *  - jstr_memmemnul never returns NULL, agrees with jstr_memmem when that is
 *    non-NULL, and returns hs + hs_len otherwise.
 *
 * Build:
 *   cc -std=c99 -E -iquote include proofs/c/memmem.c -o /tmp/memmem.i
 *   cbmc --function main --bounds-check --pointer-check --unwind 12 /tmp/memmem.i
 */
#include "cprover_stubs.h"
#include "macros.h"
#include "struct.h"
#define JSTR_HAVENT_MEMMEM_SIMD 1
#define JSTR_USE_MEMMEM_LIBC 0
#define JSTR_IMPLEMENTATION 1
#include "string.h"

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
	__CPROVER_assume(ne_len <= NE_MAX);
	char *ne = malloc(ne_len ? ne_len : 1);
	__CPROVER_assume(ne != NULL);
	for (size_t i = 0; i < ne_len; ++i)
		ne[i] = nondet_char();

	char *r = (char *)jstr_memmem(hs, hs_len, ne, ne_len);
	char *rn = (char *)jstr_memmemnul(hs, hs_len, ne, ne_len);

	__CPROVER_assert(r == NULL || (r >= hs && r <= hs + hs_len), "memmem result in range");
	__CPROVER_assert(rn != NULL, "memmemnul never NULL");
	__CPROVER_assert(rn >= hs && rn <= hs + hs_len, "memmemnul result in range");
	__CPROVER_assert(r == NULL ? rn == hs + hs_len : rn == r, "memmemnul agrees with memmem");

	if (r != NULL) {
		size_t off = (size_t)(r - hs);
		__CPROVER_assert(ne_len == 0 || off + ne_len <= hs_len, "match fits in haystack");
		for (size_t i = 0; i < ne_len; ++i)
			__CPROVER_assert(r[i] == ne[i], "needle matches at result");
		__CPROVER_assert(!(ne_len == 0 && off != 0), "empty needle returns hs");
		if (ne_len > 0) {
			for (size_t i = 0; i < off; ++i) {
				_Bool eq = 1;
				for (size_t j = 0; j < ne_len; ++j)
					eq = eq && (hs[i + j] == ne[j]);
				__CPROVER_assert(!eq, "no earlier occurrence");
			}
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
