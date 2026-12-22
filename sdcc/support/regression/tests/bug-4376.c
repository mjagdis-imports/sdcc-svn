/* Bug #4376. Compare generic and specific object pointers in both orders. */

#include <testfwk.h>
#include <stdbool.h>

static short *object;
static short **volatile indirect;
static int values[2];
static int const *volatile position;

/* Keep negation separate from the comparison being tested. */
static bool
not (bool c)
{
  return !c;
}

void
testPointerToPointer (void)
{
  indirect = &object;
  ASSERT (&object == indirect);
  ASSERT (indirect == &object);
  ASSERT (not (&object != indirect));
  ASSERT (not (indirect != &object));
}

void
testArrayPointers (void)
{
  /* Compare pointers to different elements of the same array. */
  position = &values[1];
  ASSERT (&values[0] != position);
  ASSERT (position != &values[0]);
  ASSERT (&values[0] < position);
  ASSERT (position > &values[0]);
  ASSERT (&values[0] <= position);
  ASSERT (position >= &values[0]);
  ASSERT (not (&values[0] > position));
  ASSERT (not (position < &values[0]));
  ASSERT (not (&values[0] >= position));
  ASSERT (not (position <= &values[0]));

  /* Equal pointers distinguish strict from non-strict comparisons. */
  ASSERT (&values[1] == position);
  ASSERT (position == &values[1]);
  ASSERT (not (&values[1] < position));
  ASSERT (not (position > &values[1]));
  ASSERT (not (&values[1] > position));
  ASSERT (not (position < &values[1]));
  ASSERT (&values[1] <= position);
  ASSERT (position >= &values[1]);
  ASSERT (&values[1] >= position);
  ASSERT (position <= &values[1]);
}
