/*
   bug-4340.c
   Constant reassociation in decorateType moved a literal operation found
   below the right operand of a '-' as if it entered the sum with a plus
   sign: x - (a - 0x18) + 4 was computed as x + 0x14 + a. The foo_ssr
   rewrite also assumed that the literal operation was the left operand of
   its parent: y + (a - 5) - 3 was computed as (a + (3 + 5)) - y.
 */

#include <testfwk.h>

volatile unsigned int v = 0x40, y = 1000, w = 7;

unsigned int  f1(unsigned int x)                   { return x - (v - 0x18); }
unsigned int  f2(unsigned int x)                   { return x - (v - 0x18) + 4; }
int           f3(int x, int a)                     { return x - (a - 100) + 1; }
unsigned char f4(unsigned char x, unsigned char a) { return x - (a - 24) + 4; }
unsigned int  f5(unsigned int x)                   { return x - (v + 0x18) + 4; }
unsigned int  f6(unsigned int x)                   { return x + 4 - (v - 0x18); }

unsigned int g1(void) { return y + (v - 5) - 3; }
unsigned int g2(void) { return (v - 5) + y - 3; }
unsigned int g3(void) { return y - (v - 5) - 3; }
unsigned int g4(void) { return y - (5 - v) + 3; }
unsigned int g5(void) { return y - (v + 5) - 3; }
unsigned int g6(void) { return (y - (v + 5)) - (w - 2) + 9; }
unsigned int g7(void) { return (v + 5) - y + 3; }
unsigned int g8(void) { return y + (w - (v - 5)) + 2; }
unsigned int g9(void) { return y - ((v + 5) - w) - 3; }

void
testBug (void)
{
  ASSERT (f1 (200) == 160);
  ASSERT (f2 (200) == 164);
  ASSERT (f3 (200, 150) == 151);
  ASSERT (f4 (200, 64) == 164);
  ASSERT (f5 (200) == 116);
  ASSERT (f6 (200) == 164);
  ASSERT (g1 () == 1056);
  ASSERT (g2 () == 1056);
  ASSERT (g3 () == 938);
  ASSERT (g4 () == 1062);
  ASSERT (g5 () == 928);
  ASSERT (g6 () == 935);
  ASSERT (g7 () == (unsigned int)(69 - 1000 + 3));
  ASSERT (g8 () == 950);
  ASSERT (g9 () == 935);
}
