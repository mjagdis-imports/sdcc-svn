/* bool-bitfield-init.c
   The initializer of a bool bit-field is converted to bool, so each
   constant other than 0 gives 1, in objects that are emitted as data.

   The constant objects are emitted as data, and the others by code or
   as data, depending on the memory model.
 */

#include <testfwk.h>

#include <stdbool.h>

#define FLAGS 0xa4

struct sb
{
  bool b0 : 1;
  bool b1 : 1;
  unsigned char n : 3;
};

/* a struct with the bit-fields is a member */
struct in
{
  unsigned char x;
  struct sb s;
  unsigned char y;
};

/* the bit-fields are in the second alternative */
union u
{
  unsigned char raw;
  struct
  {
    bool u0 : 1;
    bool u1 : 1;
  };
};

/* unnamed bit-fields and a second byte */
struct h
{
  bool p0 : 1;
  bool : 1;
  bool p2 : 1;
  bool : 0;
  bool q0 : 1;
};

/* a bool bit-field in the second byte of the bit-fields */
struct w
{
  unsigned int lo : 12;
  bool f : 1;
  unsigned int hi : 3;
};

const struct sb c1 = {2, 4, 5};
const struct sb c2 = {.b1 = FLAGS & 0x80};
const struct sb c3 = {FLAGS & 0x04, 1, 1};
const struct sb c4 = {0.5, -2, 0};
const struct sb c5 = {256, 0x10000L, 7};
const struct sb c6 = {FLAGS & 0x01, 0, 5};
const struct sb c7 = {1, 0, 2};
const struct sb ca[3] = {{2, 0, 1}, {0, 8, 2}, {.n = 3, .b0 = 0x40}};
const struct in ci = {0x11, {4, 4, 4}, 0x22};
const union u cu = {.u1 = 2};
const struct h ch = {2, 2, 2};
const struct w cw = {0xabc, 0x10, 5};

struct sb g1 = {2, 4, 5};
struct sb g2 = {.b1 = FLAGS & 0x80};
struct w gw = {0xabc, 0x10, 5};

void
testConst (void)
{
  ASSERT (c1.b0 == 1 && c1.b1 == 1 && c1.n == 5);
  ASSERT (c2.b0 == 0 && c2.b1 == 1 && c2.n == 0);
  ASSERT (c3.b0 == 1 && c3.b1 == 1 && c3.n == 1);
  ASSERT (c4.b0 == 1 && c4.b1 == 1 && c4.n == 0);
  ASSERT (c5.b0 == 1 && c5.b1 == 1 && c5.n == 7);

  /* the constants 0 and 1 */
  ASSERT (c6.b0 == 0 && c6.b1 == 0 && c6.n == 5);
  ASSERT (c7.b0 == 1 && c7.b1 == 0 && c7.n == 2);
}

void
testConstAggregate (void)
{
  ASSERT (ca[0].b0 == 1 && ca[0].b1 == 0 && ca[0].n == 1);
  ASSERT (ca[1].b0 == 0 && ca[1].b1 == 1 && ca[1].n == 2);
  ASSERT (ca[2].b0 == 1 && ca[2].b1 == 0 && ca[2].n == 3);

  ASSERT (ci.x == 0x11 && ci.s.b0 == 1 && ci.s.b1 == 1 && ci.s.n == 4 && ci.y == 0x22);

  ASSERT (cu.u0 == 0 && cu.u1 == 1);
}

void
testConstLayout (void)
{
  ASSERT (ch.p0 == 1 && ch.p2 == 1 && ch.q0 == 1);

  ASSERT (cw.lo == 0xabc && cw.f == 1 && cw.hi == 5);
}

void
testGlobal (void)
{
  ASSERT (g1.b0 == 1 && g1.b1 == 1 && g1.n == 5);
  ASSERT (g2.b0 == 0 && g2.b1 == 1 && g2.n == 0);
  ASSERT (gw.lo == 0xabc && gw.f == 1 && gw.hi == 5);
}

void
testStatic (void)
{
  static const struct sb sc = {FLAGS & 0x20, 6, 3};
  static struct sb s1 = {2, 4, 5};

  ASSERT (sc.b0 == 1 && sc.b1 == 1 && sc.n == 3);
  ASSERT (s1.b0 == 1 && s1.b1 == 1 && s1.n == 5);
}
