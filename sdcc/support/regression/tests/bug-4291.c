/* bug-4291.c
   A constant floating-point comparison selected the true branch incorrectly.
 */

#include <testfwk.h>

#pragma disable_warning 85

static float f(float a, float b)
{
    return 0.25f == 0.0f ? 8.0f : 0.0f;
}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0.0f, 0.0f) == 0.0f);
#endif
}
