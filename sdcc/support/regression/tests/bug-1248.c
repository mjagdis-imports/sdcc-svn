/* bug-1248.c
   PIC16: printf with two %hd parameters fail.
*/

#include <testfwk.h>

#include <stdio.h>
#include <string.h>

void
testBug1248 (void)
{
  char buf[32];

  unsigned char c1 = 200;
  unsigned char c2 = 100;
  signed char s1 = -56;
  signed char s2 = -100;
  int i1 = -32768;  /* an int, NOT the literal -32768: 32768 overflows the
                        16-bit int, so that literal would be a long and its
                        4-byte vararg would misalign the remaining args */

  /* The reported case: two char parameters must both print correctly. */
  sprintf (buf, "%hd %hd", s1, s2);
  ASSERT (!strcmp (buf, "-56 -100"));

  /* Two unsigned chars via %hu. */
  sprintf (buf, "%hu %hu", c1, c2);
  ASSERT (!strcmp (buf, "200 100"));

  /* More than two parameters. */
  sprintf (buf, "%hd %hd %hd %hd", s1, s2, (signed char) -1, (signed char) -2);
  ASSERT (!strcmp (buf, "-56 -100 -1 -2"));

  /* Mixed with plain int conversions. */
  sprintf (buf, "%hd %d %hd", s1, i1, s2);
  ASSERT (!strcmp (buf, "-56 -32768 -100"));
}
