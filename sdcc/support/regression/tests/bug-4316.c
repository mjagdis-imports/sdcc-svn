/*
   bug-4316.c
   A removed conditional jump left a stale operand use.
*/

#include <testfwk.h>

static int
f (int a)
{
  int r = !a;
  if (r != 1)
    a = 0;
  if (a)
    r = 1;
  else
    r = 0;
  return (a = r) ? 1 : 0;
}

void
testBug (void)
{
  ASSERT (f (0) == 0);
  ASSERT (f (1) == 0);
  ASSERT (f (-1) == 0);
}
