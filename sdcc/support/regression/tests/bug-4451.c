/* bug-4451.c
   The register allocator must not fold "y = t" into the definition
   of t while an intervening store through a pointer (which may
   alias y) sits between them.  The buggy fold hoists the write to
   y above that store, so the store clobbers y again and the final
   value is 0 instead of 3.
*/

#include <testfwk.h>

unsigned char a, b, y;

void
f (unsigned char *p)
{
  unsigned char t = a + b;
  *p = 0;
  y = t;
}

void
testBug (void)
{
#ifndef __SDCC // Bug not yet fixed
  a = 1;
  b = 2;
  f (&y);
  ASSERT (y == 3);
#endif
}

