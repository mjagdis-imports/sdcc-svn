/*
   bug-4421.c

   PIC16: constant-shift code generation defects in
   shiftR2Left2Result() and pic16_genLeftShiftLiteral():
*/

#include <testfwk.h>

typedef unsigned char u8;
typedef unsigned int u16;
typedef unsigned long u32;
typedef signed char s8;
typedef int s16;
typedef long s32;

static s8
narrow_shl8 (u32 x)
{
  return (s8) ((u32) (x << 8));
}

static s8
narrow_shl1 (u32 x)
{
  return (s8) ((u32) (x << 1));
}

static s16
sign_shr17 (s32 gs)
{
  return (s16) (gs >> 17);
}

static s16
sign_shr18 (s32 gs)
{
  return (s16) (gs >> 18);
}

static s16
sign_shr19 (s32 gs)
{
  return (s16) (gs >> 19);
}

static u32
overlap_shr15 (s16 x)
{
  u32 v0 = (u32) ((u32) x);
  s32 v2 = 5;
  v2 = (s32) ((u32) v0 >> 15);
  return (u32) v0 ^ (u32) v2;
}

void
testBug (void)
{
  /* shifted out entirely: must be zero regardless of x */
  ASSERT (narrow_shl8 (0x9ac5eae7UL) == 0);
  ASSERT (narrow_shl8 (0x8071c30fUL) == 0);
  ASSERT (narrow_shl8 (0xFFFFFFFFUL) == 0);
  /* low byte of (x << 1) */
  ASSERT (narrow_shl1 (0x9ac5eae7UL) == (s8) (0x9ac5eae7UL << 1));
  ASSERT (narrow_shl1 (0x8071c30fUL) == (s8) (0x8071c30fUL << 1));

  /* sign propagation for 17-19 bit right shifts */
  ASSERT (sign_shr17 ((s32) 0x9ac5eae7L) == (s16) ((s32) 0x9ac5eae7L >> 17));
  ASSERT (sign_shr17 ((s32) 0x8071c30fL) == (s16) ((s32) 0x8071c30fL >> 17));
  ASSERT (sign_shr18 ((s32) 0x9ac5eae7L) == (s16) ((s32) 0x9ac5eae7L >> 18));
  ASSERT (sign_shr18 ((s32) 0x8071c30fL) == (s16) ((s32) 0x8071c30fL >> 18));
  ASSERT (sign_shr19 ((s32) 0x9ac5eae7L) == (s16) ((s32) 0x9ac5eae7L >> 19));
  ASSERT (sign_shr19 ((s32) 0x8071c30fL) == (s16) ((s32) 0x8071c30fL >> 19));

  /* overlapping source/destination right shift */
  ASSERT (overlap_shr15 ((s16) 88441896UL) ==
          ((u32) ((u32) (s16) 88441896UL) ^ (u32) ((s32) ((u32) (s16) 88441896UL >> 15))));
  ASSERT (overlap_shr15 ((s16) 0x1234) ==
          ((u32) ((u32) (s16) 0x1234) ^ (u32) ((s32) ((u32) (s16) 0x1234 >> 15))));
}

