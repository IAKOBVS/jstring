#define _XOPEN_SOURCE 700
#include <stdio.h>

static void
show(unsigned long long v, unsigned int base)
{
	char buf[128];
	char *end = jstr_ulltoa_thousep_p(v, buf, base, ',');
	printf("base %-2u %5llu -> \"%s\" (%td chars)\n", base, v, buf, end - buf);
}

int
main(void)
{
	show(8, 2);
	show(16, 2);
	show(999, 2);
	show(1000, 2);
	show(65535, 2);
	show(999, 16);
	show(1000, 16);
	show(1000, 10);
	return 0;
}
