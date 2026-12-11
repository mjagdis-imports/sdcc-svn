/* bug-4311.c
   Compilation regression reproducer for bug 4311.
 */

#include <testfwk.h>

#include <stdint.h>

typedef uint16_t V;
typedef uint16_t U;
typedef uint32_t C;

#if 0 // Bug not yet fixed
static V g(V u,V v)
{
    return ((V)(((C)(U)((((v)>(u))?u:((V)255UL ))))-((C)(U)(((V)(-(C)(U)(u)))))));
}

uint16_t f(uint16_t a,uint16_t b)
{
    V x=a,y=b;
    x=((V)(((C)(U)(a))|((C)(U)(((V)(~(C)(U)(((V)256UL ))))))));
    y=((V)(((C)(U)(b))/(((C)(U)(x)|1u))));
    x=g(x,((V)(((C)(U)(g(((V)65535UL ),y)))*((C)(U)(((V)(((C)(U)(((V)1UL )))|((C)(U)(y)))))))));
    if (((x)==(y)))
    {
        y=g(y,b);
    }
    else
    {
        y=g(a,x);
    }
    return g(((V)(((C)(U)(x))<<(((C)(U)(a)&15u)))),((V)(((C)(U)(y))-((C)(U)(b)))));
}

// Minimal variant: since x = a | 0xfeff >= 0xfeff, y = b / (x | 1) can only
// be 0 or 1, making (y | 1) the constant 1.  Generalized constant propagation
// (disabled with --nogenconstprop) replaces (y | 1) with 1, producing z * 1.
// This reaches genMult() in the Z80 back end, which rejects multiplying by 1.
static uint16_t
minF (uint16_t a, uint16_t b, uint16_t z)
{
  uint16_t x = a | 0xfeffu;
  uint16_t y = b / (x | 1u);
  return z * (y | 1u);
}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
    (void)minF(0, 0, 0);
#endif
}
