/* bug-4286.c
   Compilation regression reproducer for bug 4286.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
uint64_t f(uint64_t a){return a^a;}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0);
#endif
}
