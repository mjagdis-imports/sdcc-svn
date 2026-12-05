/* bug-4288.c
   Compilation regression reproducer for bug 4288.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
typedef int32_t V;
typedef uint32_t U;typedef uint32_t C;
typedef int64_t W;
static V frombits(U x){return x<=2147483647L?(V)x:(V)(-1-(V)(U)~x);}
int32_t f(int32_t a,int32_t b){V y=((V)(7L));return frombits((U)((W)(frombits((U)((uint16_t)(a))))*(W)(y)));}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
