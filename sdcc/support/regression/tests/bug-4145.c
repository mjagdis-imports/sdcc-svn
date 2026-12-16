/* Check evaluation of expressions that use constexpr objects. */
#include <testfwk.h>
#ifdef __SDCC
#pragma std_c23
#elif !defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

#ifndef SKIP_C23
constexpr int globalConstant = 3;
static int calls;

static int
nextValue (void)
{
  ++calls;
  return 1;
}

static int
calculate (int operation, int x)
{
  constexpr int c = 3;
  switch (operation)
    {
    case 0:
      return x + c;
    case 1:
      return c + x;
    case 2:
      return x - c;
    case 3:
      return c - x;
    case 4:
      return x * c;
    case 5:
      return c * x;
    case 6:
      return x / c;
    case 7:
      return c / x;
    case 8:
      return x % c;
    case 9:
      return x << c;
    case 10:
      return c << x;
    case 11:
      return x & c;
    case 12:
      return x | c;
    case 13:
      return x ^ c;
    case 14:
      return x == c;
    case 15:
      return x < c;
    case 16:
      return x ? c : 4;
    case 17:
      return x ? 4 : c;
    case 18:
      return x ? c : x;
    case 19:
      return x ? x : c;
    case 20:
      return (x + c) * 2;
    case 21:
      return (x, c);
    case 22:
      return -(x + c);
    default:
      return 0;
    }
}

static int
globalSum (int x)
{
  return x + globalConstant;
}

static int
sequence (void)
{
  constexpr int c = 3;
  return (nextValue (), c);
}

static long
longSum (long x)
{
  constexpr long c = 3;
  return x + c;
}

static float
floatSum (float x)
{
  constexpr float c = 3.0f;
  return x + c;
}

static int
indexed (int *array, int x)
{
  constexpr int c = 3;
  return array[x + c];
}

static int
constantValue (void)
{
  constexpr int c = 3;
  _Static_assert (c * 2 + 1 == 7, "constant expression");
  ASSERT (_Generic (&c, const int *: 1, default: 0));
  return c * 2 + 1;
}

#endif

void
testConstexprRuntimeExpressions (void)
{
#ifndef SKIP_C23
  static const int expected[] =
    {
      8, 8, 2, -2, 15, 15, 1, 0, 2, 40, 96, 1, 7, 6,
      0, 0, 3, 4, 3, 5, 16, 3, -8
    };
  volatile int input = 5;

  /* Check addition with a file-scope constexpr object. */
  ASSERT (globalSum (input) == 8);

  /* Check results of arithmetic, comparisons, conditional and comma expressions. */
  for (int operation = 0; operation < sizeof (expected) / sizeof (expected[0]); ++operation)
    {
      ASSERT (calculate (operation, input) == expected[operation]);
    }

  /* Select the other branch of each conditional expression. */
  input = 0;
  ASSERT (calculate (16, input) == 4);
  ASSERT (calculate (17, input) == 3);
  ASSERT (calculate (18, input) == 0);
  ASSERT (calculate (19, input) == 3);

  /* Check arithmetic results with negative input values. */
  input = -5;
  ASSERT (calculate (0, input) == -2);
  ASSERT (calculate (2, input) == -8);
  ASSERT (calculate (4, input) == -15);
  ASSERT (globalSum (input) == -2);

  /* Check that the left operand of the comma expression is evaluated once. */
  calls = 0;
  ASSERT (sequence () == 3);
  ASSERT (calls == 1);

  /* Check long and float sums and indexing using values read from volatile objects. */
  volatile long long_input = 100000L;
  volatile float float_input = 2.5f;
  int array[5] = {0, 1, 2, 3, 9};
  input = 1;
  ASSERT (longSum (long_input) == 100003L);
  ASSERT (floatSum (float_input) == 5.5f);
  ASSERT (indexed (array, input) == 9);

  /* Check a constant-expression result and the object's const qualification. */
  ASSERT (constantValue () == 7);
#endif
}
