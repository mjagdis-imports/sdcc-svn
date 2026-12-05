/* bug-4279.c
   A runtime shift count was lost while initializing the shifted operand.
 */

#include <testfwk.h>

#include <stdint.h>

static uint16_t f(uint16_t a, uint16_t b)
{
    uint16_t y = b;
    if (((uint16_t)((uint32_t)46766u >> (y & 15u))) < 32768u)
        y = a;
    return y | b;
}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0x8000u, 1u) == 0x8001u);
#endif
}
