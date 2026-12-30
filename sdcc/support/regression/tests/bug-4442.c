/* bug-4442.c
   An innue in stdbit.h that made some of its functionality unuseable, unless limits.h was also included.
*/

#include <testfwk.h>

#include <stdbit.h>

volatile unsigned char input = 1;
volatile unsigned int result;

void testBug(void)
{
    result = stdc_leading_zeros(input);
    ASSERT(result == 7); // Ugly, assumes CHAR_BIT == 8, but CHAR_BIT is in limits.h, and including that one would bypass the trigger for this bug.
}

