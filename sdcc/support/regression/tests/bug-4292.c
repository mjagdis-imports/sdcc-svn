/* bug-4292.c
   Unsigned integer addition of structure members was compiled as
   floating-point addition.

   CSE constFold() merges the constant chain
        (x + 4294967295UL) + 255UL
   into
        x + (4294967295UL + 255UL).
   The merged constant 4294967550 no longer fits in a signed 32-bit
   literal, so it was emitted as a float constant and the integer
   addition turned into a call to ___fsadd().  The merge must keep
   the type of the chain: unsigned 32-bit addition wraps modulo
   2^32, so 4294967295UL + 255UL == 254UL.

   constFold() only fires when the left operand of the inner iCode
   is itself defined in the CSE set, which the struct member access
   provides here.  The plain parameter variant g() is kept as a
   no-merge smoke test.
 */

#include <testfwk.h>

#include <stdint.h>

static uint32_t f(uint32_t a, uint32_t b)
{
    struct values { uint32_t lo, hi; } s = { a, b };
    return (uint32_t)((uint32_t)(s.hi + 4294967295UL) + 255UL);
}

static uint32_t g(uint32_t b)
{
    return (uint32_t)((uint32_t)(b + 4294967295UL) + 255UL);
}

static uint32_t k(uint32_t a, uint32_t b)
{
    struct values { uint32_t lo, hi; } s = { a, b };
    return (uint32_t)((uint32_t)(s.hi + 4294967295UL) - 255UL);
}

static uint32_t m(uint32_t a, uint32_t b)
{
    struct values { uint32_t lo, hi; } s = { a, b };
    return (uint32_t)((uint32_t)(s.hi - 1UL) - 2UL);
}

static uint32_t n(uint32_t a, uint32_t b)
{
    struct values { uint32_t lo, hi; } s = { a, b };
    return (uint32_t)((uint32_t)(s.hi - 4294967295UL) + 255UL);
}

static uint64_t h(uint64_t a, uint64_t b)
{
    struct values64 { uint64_t lo, hi; } s = { a, b };
    return (uint64_t)((uint64_t)(s.hi + 18446744073709551615ULL) + 255ULL);
}

static float q(float x)
{
    return x + 1.5f + 2.5f;
}

static int f16(int x)
{
    int t = (int)(x + 60000);
    return (int)(t + 60000);
}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    /* the original repro: f(0,0) used to come out as 0x4f800000 */
    ASSERT(f(0, 0) == 254UL);
    ASSERT(f(1, 1) == 255UL);

    /* the same constant chain without the struct access;
       constFold() does not merge it */
    ASSERT(g(0) == 254UL);
    ASSERT(g(1) == 255UL);

    /* (x + c1) - c2 branch of constFold() */
    ASSERT(k(0, 0) == 4294967040UL);
    ASSERT(k(0, 1) == 4294967041UL);

    /* (x - c1) + c2 branch of constFold() */
    ASSERT(n(0, 0) == 256UL);
    ASSERT(n(0, 1) == 257UL);

    /* (x - c1) - c2 branch of constFold(), small constants */
    ASSERT(m(0, 100) == 97UL);

    /* 64-bit wrap-around: (2^64-1) + 255 == 254 */
    ASSERT(h(0, 0) == 254ULL);
    ASSERT(h(0, 1) == 255ULL);

    /* float chains must stay float */
    ASSERT(q(0.0f) == 4.0f);

    /* signed integer chains must stay integer */
    ASSERT(f16(0) == (int)120000);
#endif
}
