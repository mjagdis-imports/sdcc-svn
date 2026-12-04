/* bug-4309.c
   Compilation regression reproducer for bug 4309.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
typedef uint64_t V;
typedef uint64_t U;typedef uint64_t C;
uint64_t f(uint64_t a,uint64_t b){V x=a,y=b;V arr[4]={a,b,((V)((C)(U)a^(C)(U)b)),((V)((C)(U)a+(C)(U)b))};V *p=arr;struct{V lo,hi;}s={a,b};x=((V)(((C)(U)(a))-((C)(U)((((s.lo)!=(((V)7ULL )))?s.lo:x)))));y=((V)(((C)(U)(b))|((C)(U)(x))));p[((uint8_t)(b)&3u)]=((V)(((C)(U)(x))>>(((C)(U)(y)&63u))));s.lo=p[((uint8_t)(a)&3u)];if(((x)!=(b))){p[((uint8_t)(((V)((uint8_t)(x))))&3u)]=((V)(((C)(U)(a))+((C)(U)(x))));}else{s.hi=((V)(((C)(U)((((p[((uint8_t)(b)&3u)])==(((V)256ULL )))?p[((uint8_t)(a)&3u)]:p[((uint8_t)(a)&3u)])))+((C)(U)(y))));}p[((uint8_t)(((V)((uint32_t)(a))))&3u)]=((V)(((C)(U)(p[((uint8_t)(a)&3u)]))+((C)(U)(x))));return ((V)(((C)(U)(((V)(((C)(U)(p[((uint8_t)(y)&3u)]))|((C)(U)(s.lo))))))|((C)(U)(((V)(((C)(U)(((V)(((C)(U)(p[((uint8_t)(a)&3u)]))-((C)(U)(((V)9107678504153015037ULL )))))))+((C)(U)(((V)255ULL )))))))));}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
