/* bug-4359.c
   An issuein comparisons between unsigned char and implicit _Bool.
 */

#include <testfwk.h>

volatile unsigned char g = 200, a = 0, res;
void foo (void) { res = g > (a != 1); } // a != 1 result optimised into _Bool.

void testBug (void)
{
  foo ();
  ASSERT (res == 1);
}

