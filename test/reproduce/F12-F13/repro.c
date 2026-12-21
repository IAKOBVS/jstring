#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>
#include <strings.h>

#define JSTR_IMPLEMENTATION
#include <jstr/stdstring.h>

int
main(void)
{
	const char a[] = "a\0b";
	const char b[] = "a\0c";
	printf("JSTR_HAVE_STRNCASECMP = %d, JSTR_TEST = %d\n", JSTR_HAVE_STRNCASECMP,
#ifdef JSTR_TEST
	       1
#else
	       0
#endif
	);
	printf("jstr_strcasecmp_len(a, b, 3) = %d   (documented: non-zero, all 3 bytes)\n", jstr_strcasecmp_len(a, b, 3));
	printf("jstr_memcasecmpeq(a, b, 3)   = %d   (binary-safe reference)\n", jstr_memcasecmpeq(a, b, 3));
	printf("strncasecmp(a, b, 3)         = %d   (libc, stops at NUL)\n", strncasecmp(a, b, 3));
	return 0;
}
