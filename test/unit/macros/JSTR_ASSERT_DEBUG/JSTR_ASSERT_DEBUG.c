#include <assert.h>
#include "jstr.h"

int
main(void)
{
	int evaluations = 0;
	JSTR_ASSERT_DEBUG(1, "true");
	JSTR_ASSERT_DEBUG((++evaluations, 1), "expression evaluated exactly once");
#if defined ENABLE_ASSERTS
	assert(evaluations == 1);
#else
	assert(evaluations == 0);
#endif
	return 0;
}
