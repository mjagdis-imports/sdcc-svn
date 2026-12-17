/* Compound literals in declaration initialisers must be initialised once. */
#include <testfwk.h>

struct S { unsigned value; };
union U { unsigned value; char other; };

static unsigned *init(unsigned *p)
{
  *p = 42;
  return p;
}

/* A second initialisation after init returns would erase its store. */
void testScalar(void)
{
  unsigned *const p = init(&(unsigned){0});

  ASSERT(*p == 42);
}

/* Aggregate temporaries retain constexpr initialisers too. */
void testStruct(void)
{
  unsigned *p = init(&((struct S){0}).value);

  ASSERT(*p == 42);
}

/* Selecting a union member does not avoid the duplicate initialisation. */
void testUnion(void)
{
  unsigned *p = init(&((union U){.value = 0}).value);

  ASSERT(*p == 42);
}

/* Appending several temporaries must neither repeat nor omit any of them. */
void testSeveralDeclarations(void)
{
  unsigned *p = init(&(unsigned){0});
  unsigned *q = init(&(unsigned){1});

  ASSERT(*p == 42);
  ASSERT(*q == 42);
}

/* Initialising a literal must follow earlier declarations in its block. */
void testInitialisationOrder(void)
{
  volatile unsigned seed = 7;
  unsigned value = seed;
  unsigned *p = &(unsigned){value};

  ASSERT(*p == 7);
}
