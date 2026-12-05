/* bug-4292.c
   Unsigned integer addition of structure members was compiled as floating-point addition.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t f(uint32_t a, uint32_t b)
{
    struct values { uint32_t lo, hi; } s = { a, b };
    return (uint32_t)((uint32_t)(s.hi + 4294967295UL) + 255UL);
}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0, 0) == 254UL);
#endif
}
