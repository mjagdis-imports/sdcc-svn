/* bug-1372.c
   PIC16: bit operations on register variables must compile and run correctly.
   A register struct with a bitfield must be assignable via the bitfield,
   and the assigned bit must be readable back.
*/

#include <testfwk.h>

void
testBug1372 (void)
{
  register struct Flags {
    unsigned char a:1;
  } F;

  F.a = 1;
  ASSERT (F.a == 1);

  F.a = 0;
  ASSERT (F.a == 0);
}
