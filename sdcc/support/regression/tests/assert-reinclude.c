/* Test that including <assert.h> again reflects the current state of NDEBUG. */

#include <testfwk.h>

/* Use an always-true condition to test evaluation without linking the
   assertion failure handler on very small targets. */
static volatile unsigned char count;

#undef NDEBUG
#include <assert.h>

static void enabled (void)
{
  assert (++count || 1);
}

#define NDEBUG
#include <assert.h>

static void disabled (void)
{
  assert (++count || 1);
}

#undef NDEBUG
#include <assert.h>

static void reenabled (void)
{
  assert (++count || 1);
}

void testReinclude (void)
{
  count = 0;
  enabled ();
  ASSERT (count == 1);
  disabled ();
  ASSERT (count == 1);
  reenabled ();
  ASSERT (count == 2);
}
