/* bug-4282.c
   Miscompilations reported for the Z80 port.

   The first test checks a shifted constant and its addition, which
   were miscompiled by constant propagation.

   The second and third tests check fallthrough from an empty basic
   block (one without iCodes).  The labels A to D below describe the
   blocks remaining after dead code and redundant jumps are removed,
   not all the blocks originally generated for the conditional arms.

   In both loops, B remains reachable from the loop condition A.
   C follows B in block order but loses its incoming edges when the
   conditional branches are eliminated, and is marked noPath.
   Fallthrough from the empty B must skip C and reach D.  Otherwise
   the graph has a spurious edge to C, which has no outgoing edges,
   and the loop back edge and eventually the return can be lost.

   Note: f_dead_loop and f_dropped_branch deliberately have external
   linkage.  With static linkage and constant arguments the optimizer
   folds the function bodies away before code generation, which hides
   the control-flow defect; external linkage forces the bodies to be
   generated, so these tests actually exercise the fixed code path.
  */

#include <testfwk.h>

#include <stdint.h>

#pragma disable_warning 85

static uint16_t f_shifted_const (uint16_t a, uint16_t b)
{
    uint16_t x = 0x8100u;
    return (uint16_t)((uint16_t)((uint32_t)x << (x & 15u)) + x);
}

uint16_t f_dead_loop (uint16_t a, uint16_t b)
{
    uint16_t x = a;
    uint16_t y = b;
    /* Neither x nor y affects the returned value.  After the dead
       assignments and redundant branches are eliminated, the
       relevant blocks in block order are:

         A  loop condition
         B  empty block formerly testing a < b (reachable)
         C  empty block formerly testing 1u <= x (noPath)
         D  join after the if/else, containing the loop back edge

       The blocks for the second and third operands of ?: and the
       else arm have already been simplified away. */
    for (uint16_t i = 0; /* A */ i < 4; /* D */ ++i)
    {
        if (a < b)   /* B */
            y = (1u <= x) /* C */ ? (uint16_t) (3u - 59072u) : (uint16_t) (i | 32881u);
        else
            y = (uint16_t) ((uint32_t) (0u / ((i) | 1u)) << ((8112u) & 15u));
        x = (uint16_t) (- (uint32_t) b);   /* D */
    }
    return (uint16_t) (- (uint32_t) 2u);
}

static uint16_t g (uint16_t u, uint16_t v)
{
    return v;
}

uint16_t f_dropped_branch (uint16_t a, uint16_t b)
{
    uint16_t x = a;
    uint16_t y = b;
    uint16_t arr[4] = { a, b, (uint16_t) (a ^ b), (uint16_t) (a + b) };
    if (y >= 22184u)
        x = (uint16_t) (arr[b & 3u] - 3655u);
    else
        x = g (a, arr[3u]);
    y = (uint16_t) ((a % 3u) + (x & 16u));
    /* The second assignment to x overwrites the first.  After the
       unused conditional results and redundant jumps are eliminated,
       the relevant blocks in block order are:

         A  loop condition
         B  empty block formerly testing the outer ?: (reachable)
         C  empty block formerly testing b >= i (noPath)
         D  join after the outer ?:, containing the second assignment
            and loop back edge

       The original blocks evaluating 8u, arr[2u] and i have
       already been simplified away. */
    for (uint16_t i = 0; /* A */ i < 3; /* D */ ++i)
    {
        x = ((uint16_t) (- (uint32_t) y) > y) /* B */
            ? ((b >= i) /* C */ ? 8u : arr[2u]) : i;
        x = (uint16_t) ((a / 65535u) & (arr[b & 3u] | arr[b & 3u]));   /* D */
    }
    return (arr[y & 3u] != g (32767u, x)) ? arr[3u] : g (arr[b & 3u], b);
}

void
testBug (void)
{
    ASSERT (f_shifted_const (0, 0) == 0x0200u);
    ASSERT (f_dead_loop (0, 0) == 0xfffeu);
    ASSERT (f_dead_loop (65535, 65535) == 0xfffeu);
    ASSERT (f_dead_loop (32768, 1) == 0xfffeu);
    ASSERT (f_dropped_branch (65535, 65535) == 0xfffeu);
    ASSERT (f_dropped_branch (256, 128) == 0x180u);
    ASSERT (f_dropped_branch (128, 256) == 0x180u);
}
