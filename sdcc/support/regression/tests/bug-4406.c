/* bug-4406.c
   Bug in an optimisation of & with 64-bit constants. The 64-bit constant would go through double potentetilly, loosing precision.
 */

#include <testfwk.h>

unsigned char f(unsigned int x)
{
    if (x & 0x7FFFFFFFFFFFFFFFLL)
        return 1;

    return 0;
}

void testBug(void)
{
    ASSERT(f(0x8000) == 1);
    ASSERT(f(0x0001) == 1);
    ASSERT(f(0x0000) == 0);
}

