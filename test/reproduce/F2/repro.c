#define _XOPEN_SOURCE 700
#include <stdint.h>
#include <stdio.h>

int
main(void)
{
	char *s = NULL;
	size_t sz = 0, cap = 0;
	char src[4] = "x";
	fprintf(stderr, "before: s=%p sz=%zu cap=%zu\n", (void *)s, sz, cap);
	jstr_ret_ty ret = jstr_append_len(&s, &sz, &cap, src, SIZE_MAX);
	fprintf(stderr, "after: ret=%d s=%p sz=%zu cap=%zu\n", (int)ret, (void *)s, sz, cap);
	return 0;
}
