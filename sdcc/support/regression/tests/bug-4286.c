/* bug-4286.c
   Compilation regression reproducer for bug 4286.
 */

#include <testfwk.h>

#include <stdint.h>

uint64_t f(uint64_t a){return a^a;}

void
testBug (void)
{
    (void)f(0);
}

