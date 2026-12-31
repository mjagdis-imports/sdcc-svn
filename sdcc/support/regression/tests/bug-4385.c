/* Bitwise AND of a bit in memory or carry with a byte-sized boolean. */

#include <testfwk.h>

#ifndef __SDCC_mcs51
#define __bit _Bool
#endif

static __bit flag;
static volatile _Bool sink;

static __bit
ready (void)
{
  return flag;
}

static void
local (unsigned char n)
{
  _Bool p = n > 10;
  sink = flag & p;
}

static void
param (_Bool p)
{
  sink = ready () & p;
}

void
testBitBool (void)
{
  for (unsigned char i = 0; i < 4; i++)
    {
      flag = i & 1;
      local (10 + (i >> 1));
      ASSERT (sink == (i == 3));
      param (i >> 1);
      ASSERT (sink == (i == 3));
    }
}
