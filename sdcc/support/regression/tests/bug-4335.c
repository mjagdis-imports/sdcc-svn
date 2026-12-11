/* bug-4335.c
   Z80: int32 bit-conversion/conditional-select corrupts one byte.

   genSub() in src/z80/gen.c subtracts multi-byte integers byte by
   byte.  Its generic path loads the left operand's byte into A before
   subtracting the right operand's byte for the same offset.  When the
   register allocator places the right operand's byte in A, that load
   clobbers it and the following "sbc a, a" computes -C instead of
   left - right: if the previous (less significant) byte borrowed, the
   result byte becomes 0xff.  In the reproducer below this corrupts
   byte 2 of the 32-bit result for 21 of the 42 test vectors.

   The fix adds an explicit right-in-A case to genSub(): the right
   operand's byte is saved to a dead temporary register before the
   left operand's byte is loaded into A.
 */

#include <testfwk.h>

#include <stdint.h>

typedef int32_t V;
typedef uint32_t U;
typedef uint32_t C;

/* Two's complement bit-pattern conversion.  This is the identity on
   bit patterns, but it forces the value through the integer
   conversion code paths. */
static V
frombits (U x)
{
  return x <= 2147483647L ? (V) x : (V) (-1 - (V) (U) ~x);
}

static int32_t
f (int32_t a, int32_t b)
{
  V x = a;
  struct { V lo, hi; } s = { a, b };
  uint32_t lhs = (U) b ^ (U) x;
  int32_t rhs = (s.hi <= 255) ? 7 : s.hi;
  int32_t sel = (lhs != (uint32_t) rhs) ? s.hi : 7;
  return frombits ((U) (-(C) (U) (sel)));
}

static const int32_t va[] =
{
  (int32_t) 0x00000000,
  (int32_t) 0x80000000,
  (int32_t) 0x7fffffff,
  (int32_t) 0x7fffffff,
  (int32_t) 0x80000000,
  (int32_t) 0x00000001,
  (int32_t) 0x80000000,
  (int32_t) 0xffffffff,
  (int32_t) 0x00000008,
  (int32_t) 0x00000002,
  (int32_t) 0x7fffffff,
  (int32_t) 0xffffffff,
  (int32_t) 0x7ffffffe,
  (int32_t) 0x00008000,
  (int32_t) 0x00008000,
  (int32_t) 0x80000001,
  (int32_t) 0x9e093925,
  (int32_t) 0xf499d859,
  (int32_t) 0x6014e86e,
  (int32_t) 0xc4de680d,
  (int32_t) 0xb93bc96d,
  (int32_t) 0x904c60ca,
  (int32_t) 0x2e1bc43b,
  (int32_t) 0xa5740f20,
  (int32_t) 0x350c2f1f,
  (int32_t) 0x982189d8,
  (int32_t) 0x324c1b54,
  (int32_t) 0x69f2b329,
  (int32_t) 0x9fbc31ba,
  (int32_t) 0xe3dcc0d7,
  (int32_t) 0x276271e6,
  (int32_t) 0x30752a28,
  (int32_t) 0x00000000,
  (int32_t) 0x00000001,
  (int32_t) 0xffffffff,
  (int32_t) 0x00000000,
  (int32_t) 0x55555555,
  (int32_t) 0x04030201,
  (int32_t) 0x00000000,
  (int32_t) 0x000000ff,
  (int32_t) 0x0000ffff,
  (int32_t) 0x00ffffff,
};

static const int32_t vb[] =
{
  (int32_t) 0x00000000,
  (int32_t) 0x7fffffff,
  (int32_t) 0x80000000,
  (int32_t) 0x7fffffff,
  (int32_t) 0x80000000,
  (int32_t) 0x00000001,
  (int32_t) 0xffffffff,
  (int32_t) 0x80000000,
  (int32_t) 0x00000007,
  (int32_t) 0x00000001,
  (int32_t) 0x80000001,
  (int32_t) 0x00000008,
  (int32_t) 0x00000002,
  (int32_t) 0x000000ff,
  (int32_t) 0x0000000f,
  (int32_t) 0x00000001,
  (int32_t) 0x52d9c394,
  (int32_t) 0xfe1e839c,
  (int32_t) 0xb9d62730,
  (int32_t) 0x7a4360de,
  (int32_t) 0x2f7c55ec,
  (int32_t) 0x7e480e79,
  (int32_t) 0x27242f4b,
  (int32_t) 0x2ae255a9,
  (int32_t) 0x8b442f04,
  (int32_t) 0xebe751c5,
  (int32_t) 0xdad53930,
  (int32_t) 0x1c48aba0,
  (int32_t) 0x647e5a2f,
  (int32_t) 0x28fb384c,
  (int32_t) 0x89d38bae,
  (int32_t) 0x077b01eb,
  (int32_t) 0x00000001,
  (int32_t) 0x00000000,
  (int32_t) 0x00000000,
  (int32_t) 0xffffffff,
  (int32_t) 0xaaaaaaaa,
  (int32_t) 0x00000000,
  (int32_t) 0x04030201,
  (int32_t) 0x00000001,
  (int32_t) 0x00000001,
  (int32_t) 0x00000001,
};

static const int32_t ve[] =
{
  (int32_t) 0x00000000,
  (int32_t) 0x80000001,
  (int32_t) 0x80000000,
  (int32_t) 0x80000001,
  (int32_t) 0x80000000,
  (int32_t) 0xffffffff,
  (int32_t) 0x00000001,
  (int32_t) 0x80000000,
  (int32_t) 0xfffffff9,
  (int32_t) 0xffffffff,
  (int32_t) 0x7fffffff,
  (int32_t) 0xfffffff8,
  (int32_t) 0xfffffffe,
  (int32_t) 0xffffff01,
  (int32_t) 0xfffffff1,
  (int32_t) 0xffffffff,
  (int32_t) 0xad263c6c,
  (int32_t) 0x01e17c64,
  (int32_t) 0x4629d8d0,
  (int32_t) 0x85bc9f22,
  (int32_t) 0xd083aa14,
  (int32_t) 0x81b7f187,
  (int32_t) 0xd8dbd0b5,
  (int32_t) 0xd51daa57,
  (int32_t) 0x74bbd0fc,
  (int32_t) 0x1418ae3b,
  (int32_t) 0x252ac6d0,
  (int32_t) 0xe3b75460,
  (int32_t) 0x9b81a5d1,
  (int32_t) 0xd704c7b4,
  (int32_t) 0x762c7452,
  (int32_t) 0xf884fe15,
  (int32_t) 0xffffffff,
  (int32_t) 0x00000000,
  (int32_t) 0x00000000,
  (int32_t) 0x00000001,
  (int32_t) 0x55555556,
  (int32_t) 0x00000000,
  (int32_t) 0xfffffff9,
  (int32_t) 0xffffffff,
  (int32_t) 0xffffffff,
  (int32_t) 0xffffffff,
};

void
testBug4335 (void)
{
  unsigned char i;
  for (i = 0; i < sizeof va / sizeof va[0]; i++)
    {
      ASSERT (f (va[i], vb[i]) == ve[i]);
    }
}
