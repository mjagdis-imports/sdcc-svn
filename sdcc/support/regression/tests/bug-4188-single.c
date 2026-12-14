/* Valid anonymous-union initialisation must retain aggregate context. */
#include <testfwk.h>
#ifdef __SDCC
#pragma std_c11
#endif

struct DistinctMembers { union { struct { int b; } a; int b; }; };

/* Even a one-member anonymous union owns its brace-enclosed initialiser. */
struct SingleUnion { union { int only; }; };
static struct SingleUnion single = {{.only = 15}};

void test_single_member_anonymous_union(void)
{
  struct SingleUnion local = {{.only = 16}};

  ASSERT(single.only == 15);
  ASSERT(local.only == 16);
  ASSERT(((struct DistinctMembers){{.b = 17}}).b == 17);
}
