/* bug-4305.c
   Regression test for the wrong result reported in bug 4305.
 */

#include <testfwk.h>

#include <stdint.h>

typedef uint32_t V;
typedef uint32_t U;typedef uint32_t C;
static V g(V u,V v){return v;}
uint32_t f(uint32_t a,uint32_t b){V x=a,y=b;V arr[4]={a,b,((V)((C)(U)a^(C)(U)b)),((V)((C)(U)a+(C)(U)b))};if(((((V)((uint32_t)(x))))!=(((V)(((C)(U)(((V)(((C)(U)(y))-((C)(U)(x))))))&((C)(U)(g(a,x)))))))){y=((V)(((C)(U)(((V)(((C)(U)(((V)((uint32_t)(x)))))*((C)(U)(a))))))^((C)(U)(((V)((uint8_t)(((V)(((C)(U)(((V)7UL )))-((C)(U)(y)))))))))));}else{x=g(x,((V)7UL ));}x=((V)(((C)(U)(b))-((C)(U)(b))));return ((V)(-(C)(U)(((V)(((C)(U)(((V)((uint16_t)(((V)2UL ))))))|((C)(U)(y)))))));}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0u, 0xffffffffu) == 1u);
#endif
}
