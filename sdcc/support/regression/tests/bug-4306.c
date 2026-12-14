/* bug-4306.c
   Regression test for the wrong result reported in bug 4306.
 */

#include <testfwk.h>

#include <stdint.h>

#pragma opt_code_size

typedef uint32_t V;
typedef uint32_t U;typedef uint32_t C;
uint32_t f(uint32_t a,uint32_t b){V x=a,y=b;x=((V)(((C)(U)(a))%(((C)(U)(((V)((uint32_t)(((V)0UL )))))|1u))));y=((V)(((C)(U)(b))+((C)(U)(x))));x=((V)((uint32_t)(((V)(((C)(U)(x))^((C)(U)(b)))))));y=((V)(((C)(U)(((V)((uint8_t)(y)))))+((C)(U)(a))));return ((V)(((C)(U)(((V)(((C)(U)(x))-((C)(U)(((V)((uint16_t)(((V)(((C)(U)(y))|((C)(U)(b)))))))))))))<<(((C)(U)(((V)(((C)(U)(y))+((C)(U)(((V)((uint16_t)(((V)256UL )))))))))&31u))));}

void
testBug (void)
{
#if 0 // Bug not yet fixed
    ASSERT(f(1u, 0xffffffffu) == 0xffff0000u);
#endif
}
