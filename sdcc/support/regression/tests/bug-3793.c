/* bug-3793.c
   PIC16: preserve the address nature of a 32-bit union access through
   optimizeFinalCast().
*/
#include <testfwk.h>

typedef union
{
    float f;
    long l;
} float_long_test;

static float test_ldexpf(float x, int pw2)
{
    float_long_test fl;
    long e;

    fl.f = x;
    e = (fl.l >> 23) & 0x000000ffL;
    e += pw2;
    fl.l = ((e & 0xffL) << 23) | (fl.l & 0x807fffffL);
    return fl.f;
}

#include <limits.h>

void testOptimizeFinalCastIsaddr(void)
{
    if(sizeof(float) * CHAR_BIT == 32 && sizeof(long) * CHAR_BIT == 32)
        {
            /* IEEE-754 32-bit float and 32-bit long are needed. */
            ASSERT(test_ldexpf(1.0f, 1) == 2.0f);
            ASSERT(test_ldexpf(1.5f, 1) == 3.0f);
            ASSERT(test_ldexpf(2.0f, 1) == 4.0f);
        }
}
