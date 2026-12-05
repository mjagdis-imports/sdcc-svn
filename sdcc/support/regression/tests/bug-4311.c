/* bug-4311.c
   Compilation regression reproducer for bug 4311.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
typedef uint16_t V;
typedef uint16_t U;typedef uint32_t C;
static V g(V u,V v){return ((V)(((C)(U)((((v)>(u))?u:((V)255UL ))))-((C)(U)(((V)(-(C)(U)(u)))))));}
uint16_t f(uint16_t a,uint16_t b){V x=a,y=b;x=((V)(((C)(U)(a))|((C)(U)(((V)(~(C)(U)(((V)256UL ))))))));y=((V)(((C)(U)(b))/(((C)(U)(x)|1u))));x=g(x,((V)(((C)(U)(g(((V)65535UL ),y)))*((C)(U)(((V)(((C)(U)(((V)1UL )))|((C)(U)(y)))))))));if(((x)==(y))){y=g(y,b);}else{y=g(a,x);}return g(((V)(((C)(U)(x))<<(((C)(U)(a)&15u)))),((V)(((C)(U)(y))-((C)(U)(b)))));}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
