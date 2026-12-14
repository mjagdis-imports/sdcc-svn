/* bug-4307.c
   Regression test for the wrong result reported in bug 4307.
 */

#include <testfwk.h>

#include <stdint.h>

#pragma opt_code_size

typedef uint32_t V;
typedef uint32_t U;typedef uint32_t C;
static V g(V u,V v){return ((V)(((C)(U)((((((V)7UL ))>=(u))?u:v)))>>(((C)(U)((((v)<(((V)7UL )))?((V)0UL ):((V)1UL )))&31u))));}
uint32_t f(uint32_t a,uint32_t b){V x=a,y=b;struct{V lo,hi;}s={a,b};x=((V)(((C)(U)(a))*((C)(U)((((((V)0UL ))==(((V)7UL )))?((V)4294967295UL ):x)))));y=((V)(((C)(U)(b))|((C)(U)(x))));x=g(x,((V)(-(C)(U)(((V)(((C)(U)(((V)1UL )))>>(((C)(U)(s.hi)&31u))))))));if(((x)<=(y))){y=g(y,b);}else{y=g(a,x);}return g(((V)(((C)(U)(x))*((C)(U)(a)))),((V)(((C)(U)(y))&((C)(U)(b)))));}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(0xffffffffu, 0xffffffffu) == 0x3fffffffu);
#endif
}
