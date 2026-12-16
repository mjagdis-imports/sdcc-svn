/* bug-4282-07.c
   The generalized constant propagator (src/SDCCgenconstprop.cc) computed
   an inverted value range for a shifted constant: when the shift range
   exceeded the target width, valinfoLeft clamped the maximum to the
   target width but left the minimum unclamped, so a range with min > max
   resulted.  Comparisons folded against such a range selected the wrong
   branch, and the function returned a wrong value.
*/

#include <testfwk.h>
#include <stdint.h>

static uint16_t f (uint16_t a, uint16_t b)
{
    uint16_t x = a;
    uint16_t y = b;
    if (((x % 62889u) | 256u) <= 2u)
        y = 2u;
    else
        x = (uint16_t) (22968u ^ (1u & a));
    x = (uint16_t) ((uint32_t) ((uint16_t) (x + 32767u)) << 14u);
    if (28274u > ((x >= a) ? b : a))
        y = (uint16_t) ((uint32_t) 61649u >> 2u);
    return (uint16_t) (58133u & (46157u | y));
}

void
testBug (void)
{
    ASSERT (f (0u, 65535u) == 0xe315u);
    ASSERT (f (2u, 65535u) == 0xe315u);
    ASSERT (f (32768u, 2u) == 0xa015u);
    ASSERT (f (1u, 32768u) == 0xa015u);
    ASSERT (f (0u, 0u) == 0xa015u);
}
