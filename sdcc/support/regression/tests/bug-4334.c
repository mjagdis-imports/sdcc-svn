/* bug-4334.c
   Regression test for the wrong result reported in bug 4334.

   On the Z80 a conditional uint32_t subtraction of the form

       x = (b + 15) - ((b == 256) ? a : 0);

   corrupted the upper bytes of the result.  When the register allocator
   placed a byte of the right-hand operand in register A (the subtraction
   accumulator), genSub() loaded the left-hand byte into A first, thereby
   clobbering the right-hand byte, and then subtracted A - A - carry
   instead of left - right - carry.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t
f (uint32_t a, uint32_t b)
{
  uint32_t x = (b + 15) - ((b == 256) ? a : 0);
  return ~(-x);
}

void
testBug (void)
{
  /* Vectors from the bug report (false branch, b != 256).  The upper
     bytes of these results were corrupted before the fix. */
  ASSERT (f (0x00000000UL, 0x00000000UL) == 0x0000000eUL);
  ASSERT (f (0x914c481cUL, 0x92874012UL) == 0x92874020UL);
  ASSERT (f (0x9057422dUL, 0x1bedf145UL) == 0x1bedf153UL);
  ASSERT (f (0xdc4dd681UL, 0xc09192f3UL) == 0xc0919301UL);
  ASSERT (f (0x61018377UL, 0xd7fffdc8UL) == 0xd7fffdd6UL);
  ASSERT (f (0x55555555UL, 0xaaaaaaaaUL) == 0xaaaaaab8UL);
  ASSERT (f (0x00000000UL, 0x04030201UL) == 0x0403020fUL);

  /* b == 256 selects the true branch (subtract a); not covered by the
     vectors in the bug report. */
  ASSERT (f (0x12345678UL, 0x00000100UL) == 0xedcbaa96UL);
  ASSERT (f (0xffffffffUL, 0x00000100UL) == 0x0000010fUL);
  ASSERT (f (0x00000000UL, 0x00000100UL) == 0x0000010eUL);
}

