#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "test.h"

int
main(void)
{

	char *s = NULL;
	size_t sz = 0, cap = 0;

	assert(jstr_asprintf(&s, &sz, &cap, "num=%d", 99) == JSTR_RET_SUCC);
	assert(sz == 6);
	assert(memcmp(s, "num=99", 7) == 0);

	assert(jstr_asprintf(&s, &sz, &cap, "x") == JSTR_RET_SUCC);
	assert(sz == 1);
	assert(memcmp(s, "x", 2) == 0);

	/* Estimator-only conversions: %m, %n and a NULL %p are compiled into
	 * the fallback estimator of a JSTR_TEST library build. */
	{
		int n = -1;
		errno = ENOENT;
		assert(jstr_asprintf(&s, &sz, &cap, "%m%n %p", &n, (void *)NULL) == JSTR_RET_SUCC);
		assert(n == (int)strlen(strerror(ENOENT)));
		assert(strncmp(s, strerror(ENOENT), (size_t)n) == 0);
		assert(sz > (size_t)n);
	}

	/* Wide-string and long-double conversions of the fallback estimator. */
	{
		wchar_t wstr[] = L"wide";
		assert(jstr_asprintf(&s, &sz, &cap, "%ls", wstr) == JSTR_RET_SUCC);
		assert(sz == 4);
		assert(memcmp(s, "wide", 5) == 0);

		assert(jstr_asprintf(&s, &sz, &cap, "%Lf", (long double)1.5) == JSTR_RET_SUCC);
		assert(sz == strlen(s));
		assert(strncmp(s, "1.5", 3) == 0);
	}

	/* Length-modifier digit bounds, wide char, and the remaining reachable
	 * flag/length arms of the fallback estimator. */
	{
		long lv = -123456789L;
		size_t zv = 42;
		ptrdiff_t tv = -42;
		intmax_t jv = -42;
		assert(jstr_asprintf(&s, &sz, &cap, "%ld %zu %td %jd", lv, zv, tv, jv) == JSTR_RET_SUCC);
		assert(sz == strlen(s));
		assert(strcmp(s, "-123456789 42 -42 -42") == 0);

		assert(jstr_asprintf(&s, &sz, &cap, "%lc", (wint_t)L'A') == JSTR_RET_SUCC);
		assert(sz == 1);
		assert(memcmp(s, "A", 2) == 0);

		/* %'d groups only when the locale defines a separator (C: none);
		 * %hd exercises the 'h' arm. */
		assert(jstr_asprintf(&s, &sz, &cap, "%'d %hd", 1234, 7) == JSTR_RET_SUCC);
		assert(sz == strlen(s));
		assert(strcmp(s, "1234 7") == 0);
	}

	jstr_free(&s, &sz, &cap);
	return EXIT_SUCCESS;
}
