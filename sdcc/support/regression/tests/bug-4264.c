/* Bug #4264. Anonymous aggregate initialisation. */
#include <testfwk.h>
#pragma std_c11
struct S { union { int a[2]; int z; }; int tail; };
struct S global = {{.a[1] = 2}, 3};
void test_array (void)
{
  struct S local = {{.a[1] = 2}, 3};
  ASSERT (global.a[0] == 0);
  ASSERT (global.a[1] == 2);
  ASSERT (global.tail == 3);
  ASSERT (local.a[0] == 0);
  ASSERT (local.a[1] == 2);
  ASSERT (local.tail == 3);
}
