/* bug-4314.c
   Regression test for the wrong result reported in bug 4314.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
typedef uint32_t V;
typedef uint32_t U;typedef uint32_t C;
uint32_t f(uint32_t a,uint32_t b){V x=a,y=b;V arr[4]={a,b,((V)((C)(U)a^(C)(U)b)),((V)((C)(U)a+(C)(U)b))};struct{V lo,hi;}s={a,b};x=((V)(((C)(U)(a))/(((C)(U)(((V)(((C)(U)(a))>>(((C)(U)(((V)0UL ))&31u)))))|1u))));y=((V)(((C)(U)(b))|((C)(U)(x))));arr[((uint8_t)(b)&3u)]=((V)(((C)(U)(x))|((C)(U)(y))));s.lo=arr[((uint8_t)(a)&3u)];if(((x)==(b))){arr[((uint8_t)((((x)!=(s.lo))?x:arr[((uint8_t)(b)&3u)]))&3u)]=((V)(((C)(U)(((V)(((C)(U)(((V)0UL )))*((C)(U)(((V)7UL )))))))-((C)(U)(x))));}else{arr[((uint8_t)(((V)((uint8_t)(s.hi))))&3u)]=((V)(((C)(U)(x))-((C)(U)(x))));}x=((V)(((C)(U)(y))%(((C)(U)(x)|1u))));if(((((V)(((C)(U)(((V)15UL )))<<(((C)(U)(arr[((uint8_t)(x)&3u)])&31u)))))>(arr[((uint8_t)(a)&3u)]))){y=((V)(((C)(U)(y))&((C)(U)(((V)(((C)(U)(arr[((uint8_t)(b)&3u)]))%(((C)(U)(((V)982606407UL ))|1u))))))));}else{y=((V)(((C)(U)(x))+((C)(U)(((V)((uint16_t)(s.hi)))))));}y=((V)(((C)(U)(y))-((C)(U)(((V)((uint16_t)(s.lo)))))));return ((V)(((C)(U)(arr[((uint8_t)(y)&3u)]))+((C)(U)(s.lo))));}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0x9aa3af60u, 0xf6bdccd7u) == 0x9aa3af60u);
#endif
}
