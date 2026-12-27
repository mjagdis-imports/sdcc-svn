/*
   bug-4427.c

   PIC16: a condition-producing & / | / ^ operation whose IFX is
   removed by label optimization after register allocation left an
   orphaned REG_CND result.  genAnd()/genOr() crashed and genXor()
   emitted a skip without its branch, corrupting results (the XOR
   case produced 0xA9 instead of 0x09 in the high byte).
   dropOrphanedConditions() in pic16_assignRegisters() now drops
   such operations, preserving volatile operand accesses.
*/

#include <testfwk.h>

#if defined(__SDCC_pic16)

typedef unsigned char u8;
typedef unsigned int u16;
typedef unsigned long u32;
typedef signed char s8;

volatile u8 bug4427_vx = 3;

u32
f_and (u16 x, u16 y)
{
  s8 v0 = 5, v1 = 5, v2 = 5;
  u8 v3 = (u8) y;
  if (x & 1)
    {
      if ((u32) v0 > (u32) x)
        v1 = 5;
    }
  if ((u32) v3 < (u32) 300)
    {
    }
  else
    {
      v1 = (s8) ((u32) v1 - (u32) v3);
    }
  return (u32) v0 ^ ((u32) v1 << 2) ^ ((u32) v2 << 3) ^ ((u32) v3 << 5);
}

u32
f_or (u16 x, u16 y)
{
  s8 v0 = 5, v1 = 5, v2 = 5;
  u8 v3 = (u8) y;
  if (x | 4)
    {
      if ((u32) v0 > (u32) x)
        v1 = 5;
    }
  if ((u32) v3 < (u32) 300)
    {
    }
  else
    {
      v1 = (s8) ((u32) v1 - (u32) v3);
    }
  return (u32) v0 ^ ((u32) v1 << 2) ^ ((u32) v2 << 3) ^ ((u32) v3 << 5);
}

u32
f_xor (u8 x, u8 y)
{
  s8 v0 = 5, v1 = 5, v2 = 5;
  u8 v3 = (u8) y;
  if (x ^ 5)
    {
      if ((u32) v0 > (u32) x)
        v1 = 5;
    }
  if ((u32) v3 < (u32) 300)
    {
    }
  else
    {
      v1 = (s8) ((u32) v1 - (u32) v3);
    }
  return (u32) v0 ^ ((u32) v1 << 2) ^ ((u32) v2 << 3) ^ ((u32) v3 << 5);
}

u32
f_vol (u8 x, u8 y)
{
  s8 v0 = 5, v1 = 5, v2 = 5;
  u8 v3 = (u8) y;
  if (bug4427_vx & 1)
    {
      if ((u32) v0 > (u32) x)
        v1 = 5;
    }
  if ((u32) v3 < (u32) 300)
    {
    }
  else
    {
      v1 = (s8) ((u32) v1 - (u32) v3);
    }
  return (u32) v0 ^ ((u32) v1 << 2) ^ ((u32) v2 << 3) ^ ((u32) v3 << 5);
}
#endif

void
testBug (void)
{
#if defined(__SDCC_pic16)

  /* v1 stays 5 in all these calls (v3 < 300), so the result is
     5 ^ (5<<2) ^ (5<<3) ^ (v3<<5) */
  ASSERT (f_and (5, 77) == 0x999);
  ASSERT (f_and (0x1234, 5) == 0x99);
  ASSERT (f_or (5, 77) == 0x999);
  ASSERT (f_or (0x1234, 5) == 0x99);
  ASSERT (f_xor (5, 77) == 0x999);
  ASSERT (f_xor ((u8) 0x1234, 5) == 0x99);
  ASSERT (f_vol (5, 77) == 0x999);
  ASSERT (f_vol ((u8) 0x1234, 5) == 0x99);
#endif
}


