#include <testfwk.h>

/* Returning a compound literal must copy the whole object, not
   treat its first initialiser as a scalar value. */
struct pair
{
  unsigned char a, b;
};

static volatile unsigned char source = 2;

static unsigned char
readSource (void)
{
  return source;
}

static struct pair
constantFirst (void)
{
  return (struct pair){1, readSource ()};
}

static struct pair
callFirst (void)
{
  return (struct pair){readSource (), 1};
}

static struct pair
allConstant (void)
{
  return (struct pair){3, 4};
}

void
testCompoundLiteralReturn (void)
{
  struct pair p;
  p = constantFirst ();
  ASSERT (p.a == 1 && p.b == 2);
  p = callFirst ();
  ASSERT (p.a == 2 && p.b == 1);
  p = allConstant ();
  ASSERT (p.a == 3 && p.b == 4);
}
