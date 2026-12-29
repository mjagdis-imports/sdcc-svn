/* Automatic compound literals initialise only when evaluated, and
   reinitialise the same object on repeated evaluation in one block. */
#include <testfwk.h>

struct S { int value; };
static int calls;

static int
nextValue (void)
{
  return ++calls;
}

static void
assign (int write, struct S *dst)
{
  if (write)
    *dst = (struct S){nextValue ()};
}

static int
assignElse (int skip)
{
  struct S dst = {0};
  if (skip)
    dst.value = -1;
  else
    dst = (struct S){nextValue ()};
  return dst.value;
}

#if !defined(__SDCC_pdk13) // Lack of RAM and ROM.
static int
assignLoop (int n)
{
  struct S dst = {0};
  while (n-- > 0)
    dst = (struct S){nextValue ()};
  return dst.value;
}
#endif

static int
assignLabel (int jump)
{
  struct S dst = {0};
  if (jump)
    goto selected;
  if (!jump)
selected:
    dst = (struct S){nextValue ()};
  return dst.value;
}

#if !defined(__SDCC_pdk13) // Lack of RAM and ROM.
static int
assignCase (int select)
{
  struct S dst = {0};
  switch (select)
  case 1:
    dst = (struct S){nextValue ()};
  return dst.value;
}
#endif

void
testUnbracedCompoundLiteral (void)
{
  struct S dst = {0};

  /* A skipped branch neither evaluates the initialiser nor stores. */
  calls = 0;
  assign (0, &dst);
  ASSERT (calls == 0 && dst.value == 0);
  calls = 0;
  assign (1, &dst);
  ASSERT (calls == 1 && dst.value == 1);
  calls = 0;
  ASSERT (assignElse (1) == -1 && calls == 0);
  calls = 0;
  ASSERT (assignElse (0) == 1 && calls == 1);

#if !defined(__SDCC_pdk13) // Lack of RAM and ROM.
  /* An unbraced loop initialises the literal once per iteration. */
  calls = 0;
  ASSERT (assignLoop (0) == 0 && calls == 0);
  calls = 0;
  ASSERT (assignLoop (3) == 3 && calls == 3);
#endif

  /* Entering through a label must not skip the initialiser. */
  calls = 0;
  ASSERT (assignLabel (1) == 1 && calls == 1);
#if !defined(__SDCC_pdk13) // Lack of RAM and ROM.
  calls = 0;
  ASSERT (assignCase (0) == 0 && calls == 0);
  calls = 0;
  ASSERT (assignCase (1) == 1 && calls == 1);
#endif
}

#if !defined(__SDCC_pdk13) // Lack of RAM and ROM.
static int
andLiteral (int flag)
{
  return flag && ((struct S){nextValue ()}).value;
}

static int
orLiteral (int flag)
{
  return flag || ((struct S){nextValue ()}).value;
}

static int
conditionalLiteral (int flag)
{
  return flag ? ((struct S){nextValue ()}).value : 0;
}
#endif

void
testSkippedOperands (void)
{
#if !defined(__SDCC_pdk13) // Lack of RAM and ROM.
  /* Both paths of each operator must produce the right value and call count. */
  calls = 0;
  ASSERT (andLiteral (0) == 0 && calls == 0);
  calls = 0;
  ASSERT (andLiteral (1) == 1 && calls == 1);
  calls = 0;
  ASSERT (orLiteral (1) == 1 && calls == 0);
  calls = 0;
  ASSERT (orLiteral (0) == 1 && calls == 1);
  calls = 0;
  ASSERT (conditionalLiteral (0) == 0 && calls == 0);
  calls = 0;
  ASSERT (conditionalLiteral (1) == 1 && calls == 1);

  /* Folding a constant condition must not retain a skipped initialiser. */
  calls = 0;
  ASSERT (!(0 && ((struct S){nextValue ()}).value));
  ASSERT (1 || ((struct S){nextValue ()}).value);
  ASSERT ((0 ? ((struct S){nextValue ()}).value : 0) == 0);
  ASSERT (calls == 0);
#endif
}

void
testLiteralUse (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !(defined(__SDCC_pdk15) && defined(__SDCC_STACK_AUTO)) // Lack of ROM.
  calls = 0;
  {
    volatile int flag = 0;
    int result = flag && ((struct S){nextValue ()}).value;
    /* Initialisers that use a literal must preserve short-circuiting, too. */
    ASSERT (result == 0 && calls == 0);
  }

  calls = 0;
  {
    /* A nested literal and taking its enclosing object's address both work. */
    struct S *p = &(struct S){((struct S){nextValue ()}).value};
    ASSERT (p->value == 1 && calls == 1);
  }
#endif

#if !defined(__SDCC_pdk13) && !(defined(__SDCC_pdk15) && defined(__SDCC_STACK_AUTO)) // Lack of ROM.
  /* Neither sizeof nor its compound literal runs the initialiser. */
  calls = 0;
  ASSERT (sizeof (((struct S){nextValue ()}).value) == sizeof (int) && calls == 0);

  /* A literal still denotes a modifiable lvalue. */
  calls = 0;
  ((struct S){nextValue ()}).value = 42;
  ASSERT (calls == 1);
#endif
}

void
testRepeatedLiteral (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !(defined(__SDCC_pdk15) && defined(__SDCC_STACK_AUTO)) // Lack of ROM.
  int count = 0;
  int *p, *first = 0;

  /* Reaching the same literal again reinitialises the same object. */
  calls = 0;
again:
  p = &(int){7};
  ASSERT (*p == 7);
  if (first)
    ASSERT (p == first);
  else
    first = p;
  *p = 9;
  if (++count < 2)
    goto again;

  /* A for-header literal is evaluated on every test of the condition. */
  for (; ((struct S){nextValue ()}).value < 3; )
    ;
  ASSERT (calls == 3);
#endif
}

#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !(defined(__SDCC_pdk15) && defined(__SDCC_STACK_AUTO)) // Lack of ROM.
static inline int
inlineLiteral (int flag, int base)
{
  return flag ? ((struct S){base + nextValue ()}).value : 0;
}
#endif

void
testArrayAndInlineLiterals (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !(defined(__SDCC_pdk15) && defined(__SDCC_STACK_AUTO)) // Lack of ROM.
  calls = 0;
  {
    /* Infer the bound and retain the original array object. */
    int (*p)[2] = &(int[]){17, nextValue ()};
    ASSERT ((*p)[0] == 17 && (*p)[1] == 1 && calls == 1);
  }

  /* Each inlined call must bind its own literal and parameters. */
  calls = 0;
  ASSERT (inlineLiteral (0, 100) == 0 && calls == 0);
  calls = 0;
  ASSERT (inlineLiteral (1, 200) == 201 && calls == 1);
#endif
}

void
testExplicitArrayPointerLiteral (void)
{
#if defined (__SDCC_mcs51) && !defined (__SDCC_STACK_AUTO) && \
    (defined (__SDCC_MODEL_LARGE) || defined (__SDCC_MODEL_MEDIUM))
  calls = 0;
  {
    /* The pointer type must be known before lowering the initialiser. */
#if defined (__SDCC_MODEL_LARGE)
    int __xdata (*p)[2] = &(int[]){17, nextValue ()};
#else
    int __pdata (*p)[2] = &(int[]){17, nextValue ()};
#endif
    ASSERT ((*p)[0] == 17 && (*p)[1] == 1 && calls == 1);
  }
#endif
}
