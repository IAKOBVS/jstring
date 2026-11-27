#define JSTR_TEST_REGISTRY_IMPL
#include "test-registry.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct jstr_test_item {
	const char *key;
	int has_args;
	jstr_test_fn fn;
} jstr_test_item;

static jstr_test_item *jstr_test_items;
static size_t jstr_test_count;
static size_t jstr_test_capacity;

void
jstr_test_register(const char *key, int has_args, jstr_test_fn fn)
{
	if (jstr_test_count == jstr_test_capacity) {
		size_t next = jstr_test_capacity ? jstr_test_capacity * 2 : 16;
		void *p = realloc(jstr_test_items, next * sizeof(*jstr_test_items));
		if (!p) {
			fputs("test registry: out of memory\n", stderr);
			exit(2);
		}
		jstr_test_items = p;
		jstr_test_capacity = next;
	}
	jstr_test_items[jstr_test_count].key = key;
	jstr_test_items[jstr_test_count].has_args = has_args;
	jstr_test_items[jstr_test_count].fn = fn;
	++jstr_test_count;
}

int
main(int argc, char **argv)
{
	size_t i;

	if (argc == 2 && strcmp(argv[1], "--list") == 0) {
		for (i = 0; i < jstr_test_count; ++i)
			puts(jstr_test_items[i].key);
		return 0;
	}
	if (argc < 2) {
		fputs("usage: suite <test-key>\n", stderr);
		return 2;
	}
	for (i = 0; i < jstr_test_count; ++i) {
		if (strcmp(jstr_test_items[i].key, argv[1]) != 0)
			continue;
		if (jstr_test_items[i].has_args)
			return jstr_test_items[i].fn.args(argc - 1, argv + 1);
		return jstr_test_items[i].fn.noargs();
	}
	fprintf(stderr, "test registry: unknown test: %s\n", argv[1]);
	return 2;
}
