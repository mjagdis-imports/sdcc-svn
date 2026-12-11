/* Bug #3584. Braces and brace elision retain anonymous subobjects. */
#include <testfwk.h>

#pragma std_c2y

struct aggregate
{
  char head;
  struct { char x, y; };
  union { char left, right; };
  char tail;
};

static const struct aggregate fileScope = {1, {2, 3}, {4}, 5};

struct wrapper { struct aggregate omitted; char end; };
static const struct wrapper missing = {.end = 11};

void test_anonymous_subobjects (void)
{
  struct aggregate local = {6, 7, 8, 9, 10};

  ASSERT (fileScope.head == 1);
  ASSERT (fileScope.x == 2);
  ASSERT (fileScope.y == 3);
  ASSERT (fileScope.left == 4);
  ASSERT (fileScope.tail == 5);
  ASSERT (local.head == 6);
  ASSERT (local.x == 7);
  ASSERT (local.y == 8);
  ASSERT (local.left == 9);
  ASSERT (local.tail == 10);
  ASSERT (missing.omitted.x == 0);
  ASSERT (missing.omitted.left == 0);
  ASSERT (missing.end == 11);
}
