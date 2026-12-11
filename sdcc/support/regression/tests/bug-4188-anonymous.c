/* Valid anonymous-union initialisation must retain aggregate context. */
#include <testfwk.h>
#ifdef __SDCC
#pragma std_c11
#endif

/* The braces belong to an anonymous union, not to its first scalar member. */
struct AnonUnion { int before; union { int first; int second; }; };
static struct AnonUnion anonymous_file = {1, {.second = 41}};
static struct AnonUnion anonymous_direct = {.before = 2, .second = 43};
static struct AnonUnion anonymous_array[2] = {[1] = {3, {.second = 47}}};

void test_anonymous_union_designators(void)
{
  struct AnonUnion automatic = {4, {.second = 53}};
  struct AnonUnion direct = {.before = 5, .second = 59};
  struct AnonUnion nested[2] = {[1] = {6, {.second = 61}}};

  ASSERT(anonymous_file.before == 1);
  ASSERT(anonymous_file.second == 41);
  ASSERT(anonymous_direct.second == 43);
  ASSERT(anonymous_array[1].second == 47);
  ASSERT(automatic.second == 53);
  ASSERT(direct.second == 59);
  ASSERT(nested[1].second == 61);
}
