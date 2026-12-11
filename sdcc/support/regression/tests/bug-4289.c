/* bug-4289.c
   Compilation regression reproducer for bug 4289.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
typedef int16_t V;
typedef uint16_t U;typedef uint32_t C;
typedef int32_t W;
static V frombits(U x){return x<=32767L?(V)x:(V)(-1-(V)(U)~x);}
int16_t f(int16_t a,int16_t b){V y=((V)(1L));return frombits((U)((W)(b)+(W)(frombits((U)((uint32_t)(y))))));}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
