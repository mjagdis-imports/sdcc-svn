/* Check that casting a void expression to void preserves its side effects. */

#include <testfwk.h>

static volatile unsigned int calls;

static void
count_call (void)
{
  ++calls;
}

void
testBug (void)
{
  calls = 0;
  (void)count_call ();
  ASSERT (calls == 1);

  (void)(void)count_call ();
  ASSERT (calls == 2);
}
