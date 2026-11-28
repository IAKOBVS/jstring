#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../rigor.h"
#include "regex.h"

int
main(void)
{
	jstr_re_ty re;
	RCHECK_EQ(jstr_re_comp(&re, "a", 0), JSTR_RE_RET_NOERROR);

	{
		char buf[] = "a";
		char *s = buf;
		size_t sz = SIZE_MAX / 2 + 1;
		size_t cap = 64;
		jstr_re_off_ty ret = jstr_internal_re_rplcn_backref_len_from_exec(&re, &s, &sz, &cap, 0, "x", 1, 0, 1, 2, 0);
		RCHECK(ret < 0);
		RCHECK_EQ(sz, SIZE_MAX / 2 + 1);
		RCHECK_EQ(cap, 64);
		RCHECK_MEM(buf, "a", 2);
	}
	{
		char buf[128];
		char *s = buf;
		size_t sz = 1;
		size_t cap = sizeof(buf);
		jstr_re_off_ty ret;
		memset(buf, 0, sizeof(buf));
		buf[0] = 'a';
		ret = jstr_internal_re_rplcn_backref_len_from_exec(&re, &s, &sz, &cap, 0, "x", SIZE_MAX, 0, 1, 2, 0);
		RCHECK(ret < 0);
		RCHECK_EQ(sz, 1);
		RCHECK_EQ(cap, sizeof(buf));
		RCHECK_MEM(buf, "a", 2);
	}
	{
		char buf[128];
		char *s = buf;
		size_t sz = SIZE_MAX;
		size_t cap = sizeof(buf);
		jstr_re_off_ty ret;
		memset(buf, 0, sizeof(buf));
		buf[0] = 'a';
		ret = jstr_internal_re_rplcn_backref_len_from_exec(&re, &s, &sz, &cap, SIZE_MAX / 2, "x", 1, 0, 1, 2, 0);
		RCHECK(ret < 0);
		RCHECK_EQ(sz, SIZE_MAX);
		RCHECK_EQ(cap, sizeof(buf));
		RCHECK_MEM(buf, "a", 2);
	}
	jstr_re_free(&re);
	return EXIT_SUCCESS;
}
