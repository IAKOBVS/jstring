#ifndef JSTR_TEST_REGISTRY_H
#define JSTR_TEST_REGISTRY_H

typedef union jstr_test_fn {
	int (*noargs)(void);
	int (*args)(int, char **);
} jstr_test_fn;

void
jstr_test_register(const char *key, int has_args, jstr_test_fn fn);

#ifndef JSTR_TEST_ARGV
#	define JSTR_TEST_ARGV 0
#endif

#ifndef JSTR_TEST_REGISTRY_IMPL

#	ifndef JSTR_TEST_KEY
#		define JSTR_TEST_KEY __FILE__
#	endif

#	if JSTR_TEST_ARGV
extern int
JSTR_TEST_ENTRY(int argc, char **argv);
#	else
extern int
JSTR_TEST_ENTRY(void);
#	endif

static void
jstr_test_register_self(void) __attribute__((constructor));
static void
jstr_test_register_self(void)
{
	jstr_test_fn fn;
#	if JSTR_TEST_ARGV
	fn.args = JSTR_TEST_ENTRY;
#	else
	fn.noargs = JSTR_TEST_ENTRY;
#	endif
	jstr_test_register(JSTR_TEST_KEY, JSTR_TEST_ARGV, fn);
}

#endif

#endif
