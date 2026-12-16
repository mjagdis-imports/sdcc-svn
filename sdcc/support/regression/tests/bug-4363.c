/* bug-4363.c

   A bug in z80 codegen for addition resulting in the wrong byte of a literal being used in an addition.

   The trigger needs both  --opt-code-size  and a large  --max-allocs-per-node
   (>= ~10500 for this reproducer on r17521; the default 3000 is safe); the
   pragmas below set both so the test needs no command-line flags.  The exact
   register allocation that exposes the bug is reproduced by the body of f()
   below, which is kept byte-for-byte minimal.
 */

#include <testfwk.h>

#pragma opt_code_size
#pragma max_allocs_per_node 200000

volatile unsigned char vmode;
volatile unsigned char vlate;
unsigned char g8;

unsigned int f (void)
{
    unsigned int s0 = 1731;
    unsigned char b0 = 213;
    unsigned int t = 0;
    if (vmode)
    {
        t = ((unsigned int)vlate << 7) + 0x1000;
        g8 = b0 + (unsigned char)t;
        return t;
    }
    return 0;
}

void
testBug (void)
{
    /* Precomputed ((v << 7) + 0x1000) so the expected values are never
       recomputed with the same (mis)compiled pattern. */
    static const unsigned char vals[8] = { 0, 1, 2, 3, 127, 128, 254, 255 };
    static const unsigned int want[8] =
        { 0x1000, 0x1080, 0x1100, 0x1180, 0x4f80, 0x5000, 0x8f00, 0x8f80 };
    unsigned char i;

    vmode = 1;
    for (i = 0; i < 8; i++)
    {
        vlate = vals[i];
        ASSERT (f () == want[i]);
    }
}
