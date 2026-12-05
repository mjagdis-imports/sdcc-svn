/* bug-4301.c
   An indexed local array store was removed from a loop.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t f(uint32_t a, uint32_t b)
{
    uint32_t p[4] = { a, b, a ^ b, a + b };
    for (uint32_t i = 0; i < 3; ++i)
        p[(uint8_t)p[2] & 3u] = i;
    return p[2];
}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(2, 0) == 0);
#endif
}
