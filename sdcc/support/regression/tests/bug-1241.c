/* bug-1241.c
   An unreferenced volatile __at array global declared in a module must be
   generated (its storage emitted), so other modules can reference it.
*/

#include <testfwk.h>

/* Buffer descriptors table, unreferenced in this module */
volatile int __at (0x400) ep_bdt[32];

void
testBug1241 (void)
{
  /* exercise the declaration: reference the array so storage is emitted */
  ASSERT (ep_bdt[0] == 0);
  ASSERT (ep_bdt[1] == 0);
  ASSERT (ep_bdt[31] == 0);
}