/* bug-4302.c
   A zero-count 64-bit shift returned the uncomplemented value.
 */

#include <testfwk.h>

#include <stdint.h>

uint64_t f(uint64_t a,uint64_t b){uint64_t x=a,y=b;uint64_t arr[4]={a,b,a^b,a+b};uint64_t *p=arr;x=0;return ~(p[(uint8_t)x&3]<<(y&63));}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(1ULL, 0ULL) == 0xfffffffffffffffeULL);
#endif
}
