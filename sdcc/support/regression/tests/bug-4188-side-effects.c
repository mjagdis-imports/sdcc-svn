/* Checking a structure-valued expression must not evaluate or duplicate it. */
#include <testfwk.h>
#ifdef __SDCC
#pragma std_c11
#endif

typedef struct I { unsigned char x; unsigned char y; } I;
struct R { I first; unsigned char tail; };
static I prior = {11, 22};
static volatile unsigned char calls;

static unsigned char tick(unsigned char a, unsigned char b)
{
  calls++;
  return a + b;
}

void test_struct_expression(void)
{
  calls = 0;
  struct R object = {(tick(1, 2), prior), 7};

  ASSERT(calls == 1);
  ASSERT(object.first.x == 11);
  ASSERT(object.first.y == 22);
  ASSERT(object.tail == 7);
}

/* Type checking must not emit a call from an unevaluated operand. */
void test_unevaluated_expression(void)
{
  calls = 0;
  int size = sizeof((struct R){(tick(3, 4), prior), 8});

  ASSERT(calls == 0);
  ASSERT(size == sizeof(struct R));
}

/* Qualification must not change which aggregate an expression initialises. */
void test_qualified_expression(void)
{
  struct R object = {*(const I *)&prior, 9};

  ASSERT(object.first.x == 11);
  ASSERT(object.first.y == 22);
  ASSERT(object.tail == 9);
}
