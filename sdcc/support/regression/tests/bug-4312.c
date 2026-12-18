/* bug-4312.c
   Internal error in the Z80 code generator ("code generator internal
   error", wassert (!pushed_a) in genOr).

   For a bitwise OR of a 32-bit value with a constant whose low byte
   is neither 0x00 nor 0xff, genOr() processes the constant byte by
   byte.  The first byte (0xf0 here) is not a fast case, so the
   fallback "or in a" runs and saves the AF pair on the stack first
   (pushed_a = true).  Bytes 1 and 2 (both 0xff) take the fast path
   that copies a run of 0xff bytes into the result and then skips
   ahead past the whole run (i = end).  The loop's pop block, which
   would have popped the saved AF pair when one of the skipped bytes
   is held in A, is skipped along with them.  The next byte (0x3b,
   not a single bit) needs the fallback again, but A is both busy
   (it holds a result byte) and already pushed - the assertion fires.

   The fast path must not skip over bytes that still need the saved
   AF pair: before copying the run of 0xff bytes it pops the pair if
   A holds a left/right byte within the run (such a byte is about to
   be overwritten with 0xff anyway), mirroring the guard genEor()
   already has for its run of 0x00 bytes.

   The odd shape of this test is deliberate: the array initializers
   and the identity function call create the register pressure that
   makes the register allocator split the OR's left operand over
   A, C, B and E with the third byte in A.  Without that split the
   assertion cannot be reached.  g() is kept as a separate function
   because the call itself - not its result - is what creates the
   pressure; SDCC does not inline it.

   The bug only shows with an optimization level enabled; the pragma
   below selects one so the test needs no command-line flags (as in
   bug-4363.c).
 */

#include <testfwk.h>

#include <stdint.h>

#pragma opt_code_speed
#pragma disable_warning 85

static uint32_t
g (uint32_t u, uint32_t v)
{
    return v;
}

uint32_t
f (uint32_t a, uint32_t b)
{
    uint32_t arr[2] = { a ^ b, a + b };
    uint32_t x = a | 0x3bfffff0u;
    x = g (arr[1], x);
    return x & arr[1];
}

void
testBug (void)
{
    /* f (a, b) == (a | 0x3bfffff0) & (a + b), with 32-bit wraparound. */
    ASSERT (f (0x11223344u, 0x55667788u) == 0x2288aac4u);
    ASSERT (f (0u, 0xffffffffu) == 0x3bfffff0u);
    ASSERT (f (0xffffffffu, 0u) == 0xffffffffu);
    ASSERT (f (0xdeadbeefu, 0x12345678u) == 0xf0e21567u);
}
