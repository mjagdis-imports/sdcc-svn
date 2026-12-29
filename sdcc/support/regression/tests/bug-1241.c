/* bug-1241.c
   An unreferenced volatile __at array global declared in a module must be
   generated (its storage emitted), so other modules can reference it.
*/

#include <testfwk.h>

/* Buffer descriptors table, unreferenced in this module */
#ifdef __SDCC_pic16
volatile int __at (0x400) ep_bdt[32];
#else // todo choose other sensible locations (in ram, not overlapping over vars or stack) for targets other than pic16.
volatile int ep_bdt[32];
#endif

void
testBug1241 (void)
{
  /* exercise the declaration: reference the array so storage is emitted */
  ASSERT (ep_bdt[0] == 0);
  ASSERT (ep_bdt[1] == 0);
  ASSERT (ep_bdt[31] == 0);
}
