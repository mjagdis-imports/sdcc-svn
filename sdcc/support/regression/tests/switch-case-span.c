/** switch-case-span.c
    Switch statements on a 32-bit condition whose lowest and highest case
    values are more than 0x7fffffff apart, and jump tables that end at the
    lowest or at the highest value of the type.
 */

#include <testfwk.h>

#include <stdint.h>

static unsigned char
signedSpan (int32_t v)
{
  switch (v)
    {
    case -2000000000:
      return 1;
    case 2000000000:
      return 2;
    default:
      return 0;
    }
}

static unsigned char
unsignedSpan (uint32_t v)
{
  switch (v)
    {
    case 0x60000000:
      return 1;
    case 0x90000000:
      return 2;
    default:
      return 0;
    }
}

static unsigned char
signedLimits (int32_t v)
{
  switch (v)
    {
    case -2147483647 - 1:
      return 1;
    case 2147483647:
      return 2;
    default:
      return 0;
    }
}

/* Consecutive values on both sides of 0x80000000 */
static unsigned char
unsignedMiddle (uint32_t v)
{
  switch (v)
    {
    case 0x7ffffffe:
      return 1;
    case 0x7fffffff:
      return 2;
    case 0x80000000:
      return 3;
    case 0x80000001:
      return 4;
    default:
      return 0;
    }
}

static unsigned char
signedTop (int32_t v)
{
  switch (v)
    {
    case 2147483640:
      return 1;
    case 2147483641:
    case 2147483642:
    case 2147483643:
    case 2147483644:
    case 2147483645:
    case 2147483646:
      return 2;
    case 2147483647:
      return 3;
    default:
      return 0;
    }
}

static unsigned char
signedBottom (int32_t v)
{
  switch (v)
    {
    case -2147483647 - 1:
      return 1;
    case -2147483647:
    case -2147483646:
    case -2147483645:
    case -2147483644:
    case -2147483643:
    case -2147483642:
      return 2;
    case -2147483641:
      return 3;
    default:
      return 0;
    }
}

static unsigned char
unsignedTop (uint32_t v)
{
  switch (v)
    {
    case 0xfffffff8:
      return 1;
    case 0xfffffff9:
    case 0xfffffffa:
    case 0xfffffffb:
    case 0xfffffffc:
    case 0xfffffffd:
    case 0xfffffffe:
      return 2;
    case 0xffffffff:
      return 3;
    default:
      return 0;
    }
}

void
testSpan (void)
{
  ASSERT (signedSpan (-2000000000) == 1);
  ASSERT (signedSpan (2000000000) == 2);
  ASSERT (signedSpan (-1999999999) == 0);
  ASSERT (signedSpan (1999999999) == 0);
  ASSERT (signedSpan (0) == 0);

  ASSERT (unsignedSpan (0x60000000) == 1);
  ASSERT (unsignedSpan (0x90000000) == 2);
  ASSERT (unsignedSpan (0x60000001) == 0);
  ASSERT (unsignedSpan (0x8fffffff) == 0);
  ASSERT (unsignedSpan (0x10000000) == 0);
  ASSERT (unsignedSpan (0) == 0);
}

void
testLimits (void)
{
  ASSERT (signedLimits (-2147483647 - 1) == 1);
  ASSERT (signedLimits (2147483647) == 2);
  ASSERT (signedLimits (-2147483647) == 0);
  ASSERT (signedLimits (2147483646) == 0);
  ASSERT (signedLimits (0) == 0);
  ASSERT (signedLimits (-1) == 0);

  ASSERT (unsignedMiddle (0x7ffffffd) == 0);
  ASSERT (unsignedMiddle (0x7ffffffe) == 1);
  ASSERT (unsignedMiddle (0x7fffffff) == 2);
  ASSERT (unsignedMiddle (0x80000000) == 3);
  ASSERT (unsignedMiddle (0x80000001) == 4);
  ASSERT (unsignedMiddle (0x80000002) == 0);
  ASSERT (unsignedMiddle (0) == 0);
  ASSERT (unsignedMiddle (0xffffffff) == 0);
}

void
testJumpTable (void)
{
  ASSERT (signedTop (2147483639) == 0);
  ASSERT (signedTop (2147483640) == 1);
  ASSERT (signedTop (2147483641) == 2);
  ASSERT (signedTop (2147483646) == 2);
  ASSERT (signedTop (2147483647) == 3);
  ASSERT (signedTop (-2147483647 - 1) == 0);
  ASSERT (signedTop (0) == 0);

  ASSERT (signedBottom (-2147483647 - 1) == 1);
  ASSERT (signedBottom (-2147483647) == 2);
  ASSERT (signedBottom (-2147483642) == 2);
  ASSERT (signedBottom (-2147483641) == 3);
  ASSERT (signedBottom (-2147483640) == 0);
  ASSERT (signedBottom (2147483647) == 0);
  ASSERT (signedBottom (0) == 0);

  ASSERT (unsignedTop (0xfffffff7) == 0);
  ASSERT (unsignedTop (0xfffffff8) == 1);
  ASSERT (unsignedTop (0xfffffff9) == 2);
  ASSERT (unsignedTop (0xfffffffe) == 2);
  ASSERT (unsignedTop (0xffffffff) == 3);
  ASSERT (unsignedTop (0) == 0);
  ASSERT (unsignedTop (0x7fffffff) == 0);
}
