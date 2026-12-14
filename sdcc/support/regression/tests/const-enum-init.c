/** const-enum-init.c
    A read of a const integer object that is defined at file scope with an
    enumeration constant as its initializer gives the value of the
    enumeration constant.
 */

#include <testfwk.h>

#include <stdbool.h>

enum e { E_A = 1, E_B = 3 };
enum { E_ANON = 5, E_NEG = -2, E_WIDE = 0x1234 };

const unsigned char cUchar = E_B;
const signed char cSchar = E_NEG;
const int cInt = E_NEG;
const unsigned int cUint = E_WIDE;
const unsigned long cUlong = E_ANON;
const bool cBool = E_B;
const enum e cEnum = E_B;
const unsigned char cParen = (E_B);
const unsigned char cBrace = { E_B };
static const unsigned char cStatic = E_B;

/* Initializers of other forms */
const unsigned char cLiteral = 3;
const enum e cEnumLiteral = 3;
const unsigned char cSum = E_B + 1;
const unsigned char cCast = (unsigned char) E_B;

const unsigned char table[4] = { 10, 11, 12, 13 };

static unsigned char
readUchar (void)
{
  return cUchar;
}

static int
readInt (void)
{
  return cInt;
}

static unsigned char
tableElement (void)
{
  return table[cUchar];
}

static unsigned char
loopCount (void)
{
  unsigned char i, n = 0;

  for (i = 0; i < cUchar; i++)
    n++;
  return n;
}

static unsigned char
isEqual (void)
{
  return cEnum == E_B;
}

static unsigned char
switchOn (void)
{
  switch (cEnum)
    {
    case E_A:
      return 10;
    case E_B:
      return 30;
    default:
      return 99;
    }
}

static unsigned char
blockStatic (void)
{
  static const unsigned char c = E_B;

  return c;
}

static unsigned char
blockAuto (void)
{
  const unsigned char c = E_B;

  return c;
}

void
testRead (void)
{
  ASSERT (cUchar == 3);
  ASSERT (cSchar == -2);
  ASSERT (cInt == -2);
  ASSERT (cUint == 0x1234);
  ASSERT (cUlong == 5);
  ASSERT (cBool == true);
  ASSERT (cEnum == E_B);
  ASSERT (cParen == 3);
  ASSERT (cBrace == 3);
  ASSERT (cStatic == 3);
}

void
testUse (void)
{
  ASSERT (readUchar () == 3);
  ASSERT (readInt () == -2);
  ASSERT (tableElement () == 13);
  ASSERT (loopCount () == 3);
  ASSERT (isEqual ());
  ASSERT (switchOn () == 30);
}

void
testOtherForms (void)
{
  ASSERT (cLiteral == 3);
  ASSERT (cEnumLiteral == E_B);
  ASSERT (cSum == 4);
  ASSERT (cCast == 3);
  ASSERT (blockStatic () == 3);
  ASSERT (blockAuto () == 3);
}
