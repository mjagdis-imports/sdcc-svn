/* bug-1745.c
   PIC16: LED_PIN = (val + 2) & 0x1 was reported (SDCC 3.0.x,
   2011) to always evaluate even (the LED stayed dark), while
   LED_PIN = val & 0x1 worked.  The two forms are mathematically
   identical, since adding 2 never changes the low bit.
*/
#include <testfwk.h>

void testBug(void)
{
  unsigned int k;
  unsigned char val;

  for (k = 0; k < 256; k++)
    {
      val = (unsigned char) k;
      ASSERT (((val + 2) & 0x1) == (val & 0x1));
    }
}
