/* bug-4290.c
   Compilation regression reproducer for bug 4290.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
typedef uint32_t V;
typedef uint32_t U;typedef uint32_t C;
uint32_t f(uint32_t a,uint32_t b){V x=a,y=b;V arr[4]={a,b,((V)((C)(U)a^(C)(U)b)),((V)((C)(U)a+(C)(U)b))};V *p=arr;for(V i0=0;i0<3;++i0){y=((V)(((C)(U)(i0))+((C)(U)(((V)0UL )))));x=b;}for(V i1=0;i1<3;++i1){y=p[((uint8_t)(x)&3u)];}return y;}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
