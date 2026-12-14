/* Unary & of an array must preserve the whole array as its target. */
#include <testfwk.h>

static char array[64];
static char *seen;

static void sink(char *p)
{
  seen = p;
}

/* Array address arithmetic must scale by the array size. */
void testArrayAddress(void)
{
  ASSERT((char *)(&array + 1) == array + sizeof array);
}

/* Check post-increment independently of arithmetic on &array. */
void testPostIncrement(void)
{
  char (*p)[64] = &array;

  sink(*p++);
  ASSERT(seen == array);
  ASSERT((char *)p == array + sizeof array);
}

/* The original reproducer compares two independently computed pointers. */
void testReportedComparison(void)
{
  char (*p)[64] = &array;

  sink(*p++);
  ASSERT(p == &array + 1);
}

/* Taking the address of an array element must preserve its row type. */
void testRowAddress(void)
{
  char rows[2][7];
  char (*p)[7] = &rows[0];

  ASSERT(&rows[0] + 1 == &rows[1]);
  ASSERT(&*p + 1 == &rows[1]);
}

/* Subtraction uses the same target size as addition. */
void testArrayAddressSubtraction(void)
{
  char rows[2][7];

  ASSERT(&rows[1] - 1 == &rows[0]);
  ASSERT(&rows[1] - &rows[0] == 1);
}
