#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>

int
main(void)
{
	const char *hs = "abc";
	printf("jstr_strstrnul(hs, \"\")        = hs%+td\n", jstr_strstrnul(hs, "") - hs);
	printf("jstr_strstrnul(hs, \"a\")       = hs%+td\n", jstr_strstrnul(hs, "a") - hs);
	printf("jstr_strstrnul(hs, \"z\")       = hs%+td\n", jstr_strstrnul(hs, "z") - hs);
	printf("jstr_strstrnul_len(hs, 3, \"\", 0) = hs%+td\n", jstr_strstrnul_len(hs, 3, "", 0) - hs);
	printf("strstr(hs, \"\")                = hs%+td\n", strstr(hs, "") - hs);
	printf("jstr_strstrnul(\"\", \"\")       = hs%+td\n", jstr_strstrnul("", "") - (const char *)"");
	return 0;
}
