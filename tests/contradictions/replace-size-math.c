#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../rigor.h"
#include "replace.h"

int
main(void)
{
	{
		char buf[] = "x";
		char *s = buf;
		size_t sz = SIZE_MAX;
		size_t cap = 1;
		RCHECK_EQ(jstr_insert_len(&s, &sz, &cap, 0, "y", 1), JSTR_RET_ERR);
		RCHECK_EQ(sz, SIZE_MAX);
		RCHECK_EQ(cap, 1);
		RCHECK_MEM(buf, "x", 2);
	}
	{
		char buf[] = "x";
		char *s = buf;
		size_t sz = SIZE_MAX;
		size_t cap = 1;
		RCHECK(jstr_rplcat_len(&s, &sz, &cap, 0, "y", 1, 0) == NULL);
		RCHECK_EQ(sz, SIZE_MAX);
		RCHECK_EQ(cap, 1);
		RCHECK_MEM(buf, "x", 2);
	}
	{
		char buf[] = "aa";
		char *s = buf;
		size_t sz = 2;
		size_t cap = 2;
		RCHECK_EQ(jstr_insertafterallchr_len(&s, &sz, &cap, 'a', "x", SIZE_MAX - 1), JSTR_RET_ERR);
		RCHECK_EQ(sz, 2);
		RCHECK_EQ(cap, 2);
		RCHECK_MEM(buf, "aa", 3);
	}
	{
		char buf[] = "abab";
		char *s = buf;
		size_t sz = 4;
		size_t cap = 4;
		jstr_twoway_ty t;
		jstr_memmem_comp(&t, "ab", 2);
		RCHECK_EQ(jstr_insertafterall_len(&s, &sz, &cap, "ab", 2, "x", SIZE_MAX / 2 + 2), JSTR_RET_ERR);
		RCHECK_EQ(sz, 4);
		RCHECK_EQ(cap, 4);
		RCHECK_MEM(buf, "abab", 5);
	}
	{
		char buf[] = "aa";
		char *s = buf;
		size_t sz = 2;
		size_t cap = 2;
		jstr_twoway_ty t;
		jstr_memmem_comp(&t, "a", 1);
		RCHECK_EQ(jstr_rplcn_len_from_exec(&t, &s, &sz, &cap, 0, "a", 1, "x", SIZE_MAX / 2 + 2, 2), (size_t)-1);
		RCHECK_EQ(sz, 2);
		RCHECK_EQ(cap, 2);
		RCHECK_MEM(buf, "aa", 3);
	}
	{
		char buf[] = "x";
		char *s = buf;
		size_t sz = 1;
		size_t cap = 1;
		RCHECK_EQ(jstr_place_len(&s, &sz, &cap, SIZE_MAX, "y", 1), JSTR_RET_ERR);
		RCHECK_EQ(sz, 1);
		RCHECK_EQ(cap, 1);
		RCHECK_MEM(buf, "x", 2);
	}
	return EXIT_SUCCESS;
}
