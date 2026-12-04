/* bug-4280.c
   Z80 code generation used the shifted operand instead of a live AND operand.
 */

#include <testfwk.h>

#include <stdint.h>

#pragma opt_code_speed

static uint16_t g(uint16_t u, uint16_t v)
{
    return ((uint16_t)((((uint16_t)(10993u ^ v)) &
                        ((uint16_t)((uint32_t)v >> (v & 15u))))));
}

static uint16_t f(uint16_t a, uint16_t b)
{
    uint16_t x = a, y = b;
    x = b;
    x = 13652u;
    return g((uint16_t)(16u & y), (15u < 8793u) ? y : 59562u);
}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0xffffu, 0xffffu) == 0);
#endif
}
