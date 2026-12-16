/* bug-4298.c
   CSE's pointer-set forwarding must not elide a load through a
   volatile-qualified pointee: *q = 2; <opaque memory write>; return *q;
   has to re-read memory when the pointee type is volatile.
 */

#include <testfwk.h>

static int storage;

#ifdef __SDCC_z80

static int
readback (volatile int *q)
{
  *q = 2;
  __asm
    ld  de, #_storage
    ld  a, #0x37
    ld  (de), a
  __endasm;

  return *q;
}

void testBug (void)
{
  ASSERT (readback (&storage) == 0x37);
}

#else

static int
readback (volatile int *q)
{
  *q = 2;
  return *q;
}

void testBug (void)
{
  ASSERT (readback (&storage) == 2);
}

#endif
