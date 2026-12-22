/* bug-1372.c
   PIC16: bit operations on register variables must compile and run correctly.
   A register struct with a bitfield must be assignable via the bitfield,
   and the assigned bit must be readable back.
*/

#include <testfwk.h>

register struct Flags {
  unsigned char a:1;
} F;

void
testBug1372 (void)
{
  F.a = 1;
  ASSERT (F.a == 1);

  F.a = 0;
  ASSERT (F.a == 0);
}
