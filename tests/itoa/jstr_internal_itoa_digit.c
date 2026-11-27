/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

#include "jstr.h"
#include "itoa.h"

struct digit_case {
	unsigned long long d;
	char expected;
};

int
main(void)
{
	static const struct digit_case cases[] = {
		{0, '0'},
		{1, '1'},
		{2, '2'},
		{7, '7'},
		{9, '9'},
		{10, 'a'},
		{15, 'f'},
		{16, 'g'},
		{35, 'z'}
	};
	static const struct digit_case last[] = {
		{2, '1'},
		{8, '7'},
		{10, '9'},
		{16, 'f'},
		{36, 'z'}
	};

	for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i)
		assert(jstr_internal_itoa_digit(cases[i].d) == cases[i].expected);

	for (size_t i = 0; i < sizeof last / sizeof last[0]; ++i) {
		assert(jstr_internal_itoa_digit(last[i].d - 1) == last[i].expected);
		assert(jstr_internal_itoa_digit(0) == '0');
		assert(jstr_internal_itoa_digit(1) != last[i].expected || last[i].d == 2);
	}

	assert(jstr_internal_itoa_digit(SIZE_MAX) == 'V');
	return EXIT_SUCCESS;
}
