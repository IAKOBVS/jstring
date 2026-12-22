#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>

#define JSTR_IMPLEMENTATION
#include "string.h"

int
main(int argc, char **argv)
{
	char buf[8] = "abcdefg";
	char dst[8];

	if (argc > 1 && strcmp(argv[1], "rev") == 0) {
		fprintf(stderr, "jstr_rev_len(buf, 0)\n");
		jstr_rev_len(buf, 0);
	} else {
		memset(dst, 'Z', sizeof dst);
		fprintf(stderr, "jstr_revcpy_len(dst, buf, 0)\n");
		jstr_revcpy_len(dst, buf, 0);
		fprintf(stderr, "dst[0]=%d\n", (int)dst[0]);
	}
	return 0;
}
