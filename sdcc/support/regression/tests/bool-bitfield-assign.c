/* bool-bitfield-assign.c
   A constant that is assigned to a bool bit-field is converted to bool,
   so each constant other than 0 gives 1. The bit-fields that share the
   byte keep their values.

   The initializers of automatic objects are assignments.
 */

#include <testfwk.h>

#include <stdbool.h>

struct sb
{
  bool b0 : 1;
  bool b1 : 1;
  unsigned char n : 3;
};

struct sb g;
struct sb ga[2];
volatile struct sb gv;

static void
reset (void)
{
  g.b0 = 0;
  g.b1 = 0;
  g.n = 5;
}

void
testAssign (void)
{
  reset ();
  g.b0 = 2;
  ASSERT (g.b0 == 1 && g.b1 == 0 && g.n == 5);
  g.b1 = 0x80;
  ASSERT (g.b0 == 1 && g.b1 == 1 && g.n == 5);

  reset ();
  g.b1 = -2;
  ASSERT (g.b0 == 0 && g.b1 == 1 && g.n == 5);
  g.b0 = 256;
  ASSERT (g.b0 == 1 && g.b1 == 1 && g.n == 5);

  reset ();
  g.b0 = 0x10000L;
  ASSERT (g.b0 == 1 && g.b1 == 0 && g.n == 5);
  g.b1 = 0.5;
  ASSERT (g.b0 == 1 && g.b1 == 1 && g.n == 5);

  /* the constants 0 and 1 */
  g.b0 = 0;
  ASSERT (g.b0 == 0 && g.b1 == 1 && g.n == 5);
  g.b0 = 1;
  g.b1 = 0;
  ASSERT (g.b0 == 1 && g.b1 == 0 && g.n == 5);
}

void
testLvalue (void)
{
  struct sb *p = &g;

  reset ();
  p->b1 = 4;
  ASSERT (g.b0 == 0 && g.b1 == 1 && g.n == 5);

  ga[1].n = 3;
  ga[1].b0 = 0;
  ga[1].b1 = 8;
  ASSERT (ga[1].b0 == 0 && ga[1].b1 == 1 && ga[1].n == 3);

  gv.n = 6;
  gv.b1 = 0;
  gv.b0 = 6;
  ASSERT (gv.b0 == 1 && gv.b1 == 0 && gv.n == 6);
}

void
testValue (void)
{
  unsigned char v = 2;

  /* the value of an assignment is the value of the bit-field */
  reset ();
  g.b0 = g.b1 = 4;
  ASSERT (g.b0 == 1 && g.b1 == 1 && g.n == 5);
  g.n = (g.b1 = 6);
  ASSERT (g.b0 == 1 && g.b1 == 1 && g.n == 1);

  /* the compiler replaces v by the constant 2 */
  reset ();
  g.b0 = v;
  ASSERT (g.b0 == 1 && g.b1 == 0 && g.n == 5);
}

void
testAuto (void)
{
  struct sb a1 = {2, 4, 5};
  struct sb a2 = {.b1 = 0xa4 & 0x80};

  ASSERT (a1.b0 == 1 && a1.b1 == 1 && a1.n == 5);
  ASSERT (a2.b0 == 0 && a2.b1 == 1 && a2.n == 0);

  reset ();
  g = (struct sb) {2, 4, 3};
  ASSERT (g.b0 == 1 && g.b1 == 1 && g.n == 3);
}
