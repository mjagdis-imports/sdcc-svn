/* bug-4282.c
   Constant propagation miscompiled a shifted constant and its addition.
 */

#include <testfwk.h>

#include <stdint.h>

#pragma disable_warning 85

static uint16_t f(uint16_t a, uint16_t b)
{
    uint16_t x = 0x8100u;
    return (uint16_t)((uint16_t)((uint32_t)x << (x & 15u)) + x);
}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0, 0) == 0x0200u);
#endif
}

