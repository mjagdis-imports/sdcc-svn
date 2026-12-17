/* bug-4291.c
   A constant floating-point comparison selected the true branch incorrectly.
 */

#include <testfwk.h>

static float f(void)
{
    return 0.25f == 0.0f ? 8.0f : 0.0f;
}

void
testBug (void)
{
    ASSERT(f() == 0.0f);
    /* Test literal negation independently of the comparison rewrite. */
    ASSERT(!0.0f);
    ASSERT(!(-0.0f));
    ASSERT(!(!0.25f));
    ASSERT(!(!(-0.25f)));
}
