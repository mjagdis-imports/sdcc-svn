/* Bug #4265. Anonymous aggregate initialisation. */
#include <testfwk.h>
#pragma std_c11
struct I { int member; };
struct S { union { struct { struct I x; struct I y; }; int z; }; struct I next[2]; };
struct S global = {{{{1}, {2}}}, {[0] = {3}, [1] = {4}}};
void test_resumption (void)
{
  struct S local = {{{{1}, {2}}}, {[0] = {3}, [1] = {4}}};
  ASSERT (global.x.member == 1);
  ASSERT (global.y.member == 2);
  ASSERT (global.next[0].member == 3);
  ASSERT (global.next[1].member == 4);
  ASSERT (local.x.member == 1);
  ASSERT (local.y.member == 2);
  ASSERT (local.next[0].member == 3);
  ASSERT (local.next[1].member == 4);
}
