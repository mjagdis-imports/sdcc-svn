/* bug-NNNN.c
   With --nosidechannels and --opt-code-size (enabled here via
   #pragma), the hc08/s08 code generator miscompiled signed
   comparisons in loops.

   For --nosidechannels, genCmp() replaces the blt/bge branches of
   a signed comparison with a branchless sequence that computes the
   0/1 result in A:

       tpa              ; A = CCR | 0x60
       psha             ; push the CCR byte
       nsa / rola / eor 1,s / rola
       adjustStack (1)  ; pop the CCR byte again
       clra / rola      ; C -> A = 0/1

   To undo the psha, adjustStack() has a --opt-code-size shortcut:
   when H is considered free, it emits pulh instead of ais #1.
   But pulh pops into H, so H receives the CCR byte (always
   >= 0x60, because TPA forces bits 5 and 6).  H may hold a live
   value that the register allocator does not track - e.g. a
   constant 0 materialised in H:X that a later sthx still reads -
   so the sthx then stores (CCR, 0) instead of (0, 0).

   In this test, the loop counter i is initialised by such an sthx
   on s08 (the counter lives in a memory slot).  It starts at
   >= 0x6000, so the loop condition i < y is false from the
   beginning, the loop body never runs, and movegt() returns the
   untouched ret = 0.  The fix pops into A instead of H: A is dead
   at that point (it is reloaded by the clra/rola sequence right
   after), and pula has the same size and flag effects as pulh.

   On hc08 the same pulh is emitted, but for this code shape the
   register allocator keeps the counter in H:X and re-initialises
   it with clrh/clrx after the transform, which masks the bug.
   The test guards the shared code on both ports.
*/

#include <testfwk.h>

/* The miscompile needs both options. */
#pragma nosidechannels
#pragma opt_code_size

int
movegt (int x, int y, int z)
{
  int i;
  int ret = 0;
  for (i = 0; i < y; i++)
    {
      if (z >= 0)
        ret = x;
      else
        ret = y;
    }
  return ret;
}

void
testBug (void)
{
  ASSERT (movegt (-1, 1, 5) == -1);
  ASSERT (movegt (1, 1, -5) == 1);
}

