/* bug-4312.c
   Compilation regression reproducer for bug 4312.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
typedef uint32_t V;
typedef uint32_t U;typedef uint32_t C;
static V g(V u,V v){return ((V)((uint16_t)(((V)(((C)(U)(v))|((C)(U)(((V)0UL ))))))));}
uint32_t f(uint32_t a,uint32_t b){V x=a,y=b;V arr[4]={a,b,((V)((C)(U)a^(C)(U)b)),((V)((C)(U)a+(C)(U)b))};V *p=arr;struct{V lo,hi;}s={a,b};x=((V)(((C)(U)(a))|((C)(U)(((V)1006632944UL )))));y=((V)(((C)(U)(b))<<(((C)(U)(x)&31u))));p[((uint8_t)(a)&3u)]=g(x,y);s.hi=p[((uint8_t)(b)&3u)];for(V k=0;k<1;++k){x=g(s.hi,x);p[((uint8_t)(k)&3u)]=((V)(((C)(U)(x))-((C)(U)(y))));}for(V i0=0;i0<2;++i0){p[((uint8_t)(g(p[((uint8_t)(i0)&3u)],p[((uint8_t)(b)&3u)]))&3u)]=((V)(((C)(U)(s.hi))|((C)(U)(x))));x=((V)(((C)(U)(x))>>(((C)(U)(((V)(((C)(U)(((V)2UL )))<<(((C)(U)(b)&31u)))))&31u))));}return ((V)(((C)(U)(g(x,p[((uint8_t)(a)&3u)])))&((C)(U)(s.hi))));}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
