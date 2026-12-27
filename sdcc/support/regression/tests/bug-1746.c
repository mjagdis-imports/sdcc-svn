/* bug-1746.c
   PIC16: a simple subroutine call in a loop, e.g.
   PORTC = add2(val) with unsigned char add2(unsigned char),
   was reported (SDCC 3.0.x, 2011) to return wrong values
   (the inline val + 2 form worked while the call form did
   not).
*/
#include <testfwk.h>

static unsigned char
add2 (unsigned char val)
{
  return val + 2;
}

void
testBug (void)
{
  unsigned char val;
  unsigned char i, j;

  /* the reporter's loop pattern */
  for (val = 0; val < 16; val++)
    {
      ASSERT (add2 (val) == val + 2);
      /* an empty delay loop, like the report's */
      for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++)
          ;
    }

  /* full unsigned-char range */
  for (val = 0; val < 255; val++)
    ASSERT (add2 (val) == (unsigned char) (val + 2));

  /* wraparound */
  ASSERT (add2 (254) == 0);
  ASSERT (add2 (255) == 1);
}
