/* bug-3877.c
 */

#include <testfwk.h>

static inline unsigned int *
counter (void)
{
  static unsigned int value = 7;
  ++value;
  return &value;
}

static unsigned int *
first (void)
{
  return counter ();
}

static unsigned int *
second (void)
{
  static unsigned int value = 41;
  unsigned int *shared = counter ();
  ASSERT (value == 41);
  return shared;
}

static inline unsigned int *
otherCounter (void)
{
  static unsigned int value = 19;
  return &value;
}

void
testInlineStatic (void)
{
  unsigned int *(*volatile indirect) (void) = counter;
  unsigned int *p = first ();
  ASSERT (*p == 8);
  ASSERT (second () == p);
  ASSERT (*p == 9);
  ASSERT (indirect () == p);
  ASSERT (*p == 10);
  ASSERT (counter () == p);
  ASSERT (*p == 11);
  ASSERT (otherCounter () != p);
  ASSERT (*otherCounter () == 19);
}
