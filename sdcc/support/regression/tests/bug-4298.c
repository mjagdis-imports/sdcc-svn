/* bug-4298.c
   CSE's pointer-set forwarding must not elide a load through a
   volatile-qualified pointee: *q = 2; <opaque memory write>; return *q;
   has to re-read memory when the pointee type is volatile.
 */

#include <testfwk.h>

static int storage;

#if defined __SDCC_z80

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

#elif defined __SDCC_mcs51

#include <8052.h>

void T2_isr(void) __interrupt(5) __using(1)
{
  storage = 0x37;
  TF2 = 0;                                //clear timer 2 interrupt
}

static int
readback (volatile int *q)
{
  *q = 2;
  TF2 = 1;                                //set timer 2 interrupt
  ET2 = 1;                                //enable timer 2 interrupt
  EA = 1;                                 //enable interrupts
  return *q;
}

#else

static int
readback (volatile int *q)
{
  *q = 0x37;
  return *q;
}

#endif

void testBug (void)
{
  ASSERT (readback (&storage) == 0x37);
}
