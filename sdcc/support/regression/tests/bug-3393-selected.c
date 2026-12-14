/* Bug #3393. Anonymous aggregate initialisation. */
#include <testfwk.h>
#pragma std_c11
union U { struct { int x, y; }; int z; };
union U global_union = {{1, 2}};
void test_union (void)
{
  union U local_union = {{1, 2}};
  ASSERT (global_union.x == 1);
  ASSERT (global_union.y == 2);
  ASSERT (local_union.x == 1);
  ASSERT (local_union.y == 2);
}
