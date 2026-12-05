/* bug-4310.c
   Compilation regression reproducer for bug 4310.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
uint64_t f(uint64_t a, uint64_t b) {
    return (uint64_t)((uint64_t)(((uint64_t)(((uint64_t)(((uint64_t)((a) + (a))) + ((uint64_t)((13313819276282398402ULL) - (13845435039478540620ULL))))) + (7923871243277711312ULL))) + ((uint64_t)(((uint64_t)((2958530657535598110ULL) + ((uint64_t)((16371068806339781838ULL) - (a))))) & ((uint64_t)(((uint64_t)((b) ^ (b))) - ((uint64_t)((9521742242477323092ULL) - (b)))))))));
}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
