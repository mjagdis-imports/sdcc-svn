/* Regression test for bug #4315. Converting float to _Bool. */
#include <testfwk.h>

void
testFloatToBool (void)
{
  volatile float x;

  x = 0.0f;
  ASSERT ((_Bool)x == 0);
  x = -0.0f;
  ASSERT ((_Bool)x == 0);
  x = 0.5f;
  ASSERT ((_Bool)x == 1);
  x = -0.5f;
  ASSERT ((_Bool)x == 1);

  _Bool b = x;
  ASSERT (b == 1);
}

void
testFloatToBitField (void)
{
  struct
  {
    _Bool b : 1;
    unsigned int u : 2;
  } bits = { 1, 0 };
  volatile float x;

  x = 0.0f;
  bits.b = x;
  ASSERT (bits.b == 0);
  x = -0.5f;
  bits.b = x;
  ASSERT (bits.b == 1);

  x = 2.75f;
  bits.u = x;
  ASSERT (bits.u == 2);
  ASSERT (bits.b == 1);
}

void
testOtherConversions (void)
{
#if !defined(__SDCC_pdk14) // Lack of memory
  volatile float x = -2.75f;
  volatile int i = 2;

  ASSERT ((int)x == -2);
  ASSERT ((_Bool)i == 1);
#endif
}
