/* Bug #3979. Several promoted designators select one union alternative. */
#include <testfwk.h>

#pragma std_c11

union colour
{
  struct { unsigned char red, green, blue, alpha; };
  unsigned long packed;
};

static const union colour fileScope = {.red = 11, .green = 22, .blue = 33, .alpha = 44};

void test_promoted_designators (void)
{
  union colour local = {.red = 11, .green = 22, .blue = 33, .alpha = 44};

  ASSERT (fileScope.red == 11);
  ASSERT (fileScope.green == 22);
  ASSERT (fileScope.blue == 33);
  ASSERT (fileScope.alpha == 44);
  ASSERT (local.red == 11);
  ASSERT (local.green == 22);
  ASSERT (local.blue == 33);
  ASSERT (local.alpha == 44);
}
