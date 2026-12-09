/* bug-2905.c an mcs51 code size regression;
   test to ensure correctness of optimisations that fixed the regression. */

#include <testfwk.h>

unsigned char spm_test(void)
{
    static unsigned char reg = 1;
    reg = ((reg & 1) ? (reg >> 1)^0xe1 : (reg >> 1));
    return(reg);
}

void testBug(void)
{
    ASSERT(spm_test() == 0xe1);
}

