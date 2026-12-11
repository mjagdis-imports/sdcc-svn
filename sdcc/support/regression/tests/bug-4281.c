/* bug-4281.c
   A self-AND of a structure member returned a stale register value.
 */

#include <testfwk.h>

#include <stdint.h>

#pragma opt_code_speed

#if 0 // Bug not yet fixed
static uint16_t f(uint16_t a, uint16_t b)
{
    struct values { uint16_t lo, hi; } s = { a, b };
    s.lo = 38815u;
    return (uint16_t)((uint32_t)(s.hi & s.hi) >> 8u);
}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0xffffu, 0xffffu) == 0x00ffu);
#endif
}
