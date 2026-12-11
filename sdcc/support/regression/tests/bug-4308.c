/* bug-4308.c
   Regression test for the wrong result reported in bug 4308.
 */

#include <testfwk.h>
#include <stdint.h>

#pragma opt_code_size

typedef uint16_t V;
typedef uint16_t U;
typedef uint32_t C;

#if 0 // Bug not yet fixed
static V g(V u,V v) // is it important that u is passed in? if not, remove it
{
    return v;
}

uint16_t f(uint16_t a,uint16_t b)
{
    V x=a,y=b;
    struct{V lo,hi;}s={a,b};
    x=((V)(((C)(U)(a))^((C)(U)(((V)(((C)(U)(((V)65535UL )))&((C)(U)(((V)2UL )))))))));
    y=((V)(((C)(U)(b))/(((C)(U)(x)|1u))));
    x=g(x,((V)(((C)(U)((((b)!=(((V)1UL )))?((V)255UL ):((V)1UL ))))<<(((C)(U)(((V)(((C)(U)(((V)65535UL )))>>(((C)(U)(s.lo)&15u)))))&15u)))));
    if (((x)>=(y)))
    {
        y=g(y,b);
    }
    else
    {
        y=g(a,x);
    }
    return g(((V)(((C)(U)(x))|((C)(U)(a)))),((V)(((C)(U)(y))+((C)(U)(b)))));
}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(127u, 65534u) == 0x01fcu);
#endif
}
