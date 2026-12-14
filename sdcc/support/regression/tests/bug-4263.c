/* Bug #4263. Anonymous aggregate initialisation. */
#include <testfwk.h>
#pragma std_c11
struct S { union { struct { int b; } a; int c; }; };
struct S global = {{.a = {.b = 1}}};
void test_aggregate (void)
{
  struct S local = {{.a = {.b = 1}}};
  ASSERT (global.a.b == 1);
  ASSERT (local.a.b == 1);
}
