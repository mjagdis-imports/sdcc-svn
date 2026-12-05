/* bug-4287.c
   Compilation regression reproducer for bug 4287.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
static int64_t frombits(uint64_t x){return x<=9223372036854775807LL?(int64_t)x:(int64_t)(-1-(int64_t)~x);}
int64_t f(int64_t a,int64_t b){return frombits((uint64_t)a^(uint64_t)a);}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
