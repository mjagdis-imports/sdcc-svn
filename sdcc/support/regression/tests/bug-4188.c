/* Valid aggregate designators may select scalar subobjects. */
#include <testfwk.h>
#ifdef __SDCC
#pragma std_c11
#endif

struct S { int member; int array[3]; };
union U { int member; unsigned char byte; };

static int source = 37;
static int scalar = {5};
static int *pointer = {&source};
static int array[3] = {[2] = {7}};
static struct S object = {.member = {9}, .array[1] = {11}};
static struct S objects[2] = {[1].member = {13}};
static union U alternative = {.member = {15}};

void test_global_designators(void)
{
  ASSERT(scalar == 5);
  ASSERT(pointer == &source);
  ASSERT(array[0] == 0);
  ASSERT(array[2] == 7);
  ASSERT(object.member == 9);
  ASSERT(object.array[1] == 11);
  ASSERT(objects[0].member == 0);
  ASSERT(objects[1].member == 13);
  ASSERT(alternative.member == 15);
}

void test_local_designators(void)
{
  int scalar = {17};
  int *pointer = {&source};
  int array[3] = {[0] = {0}, [2] = {19}};
  struct S object = {.member = {21}, .array[1] = {23}};
  struct S objects[2] = {[0].member = {0}, [1].member = {25}};
  union U alternative = {.member = {27}};

  ASSERT(scalar == 17);
  ASSERT(pointer == &source);
  ASSERT(array[0] == 0);
  ASSERT(array[2] == 19);
  ASSERT(object.member == 21);
  ASSERT(object.array[1] == 23);
  ASSERT(objects[0].member == 0);
  ASSERT(objects[1].member == 25);
  ASSERT(alternative.member == 27);
}

void test_compound_literals(void)
{
  ASSERT((int){29} == 29);
  ASSERT((struct S){.member = {31}}.member == 31);
  ASSERT((union U){.member = {33}}.member == 33);
}
