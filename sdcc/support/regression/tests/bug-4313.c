/* bug-4313.c
   Floating point arithmetic returned a result one ULP below the reference.
 */

#include <testfwk.h>
#include <stdint.h>

#pragma disable_warning 85

typedef float V;

#if 0 // Bug not yet fixed
static V bound(V x)
{
    if (x>1024.0f)
        return 1024.0f;
    if (x< -1024.0f)
        return -1024.0f;
    return x==0.0f?0.0f:x;
}

static V fdiv(V a,V b)
{
    if (b>=-0.5f&&b<=0.5f)
        b=1.0f;
    return bound(a/b);
}

static V g(V u,V v) // is it important that v is passed in? if not, remove it
{
    return bound((u)+(((V)-8.00000000f)));
}

float f(float a,float b)
{
    V x=a,y=b;
    V arr[4]={a,b,bound(a-b),bound(a+b)};
    x=fdiv(a,g(b,((V)-0.50000000f)));
    y=bound((b)-(x));
    if (((a)<=(bound((((V)2.00000000f))*(((V)0.50000000f))))))
    {
        if (((b)<(((V)-1.00000000f))))
        {
            x=bound((bound((float)(uint8_t)((int16_t)(arr[((uint8_t)(int16_t)(x)&3u)]))))+(bound((arr[((uint8_t)(int16_t)(a)&3u)])+(arr[((uint8_t)(int16_t)(b)&3u)]))));
        }
        else
        {
            y=bound((bound((((V)6.62500000f))+(a)))-(bound((a)+(((V)0.50000000f)))));
        }
    }
    else
    {
        x=bound((a)-(b));
    }
    if (((b)!=(bound((float)(uint8_t)((int16_t)(((V)8.00000000f)))))))
    {
        y=bound((y)-(bound((arr[((uint8_t)(int16_t)(y)&3u)])*(g(((V)-8.00000000f),((V)-2.00000000f))))));
    }
    else
    {
        x=bound((x)-(bound((x)+(bound((arr[((uint8_t)(int16_t)(b)&3u)])*(((V)0.00000000f)))))));
    }
    for (V i0=0;i0<2;++i0)
    {
        y=bound((x)-(bound((float)(uint16_t)((int16_t)(((V)-0.50000000f))))));
        y=bound((x)-(bound((float)(uint32_t)((int16_t)(fdiv(arr[((uint8_t)(int16_t)(x)&3u)],((V)0.50000000f)))))));
    }
    for (V i1=0;i1<1;++i1)
    {
        x=bound((y)+(bound((float)(uint16_t)((int16_t)(((V)8.00000000f))))));
        x=bound((y)+(bound((((V)-0.87500000f))+((((((V)0.25000000f))==(arr[((uint8_t)(int16_t)(y)&3u)]))?((V)8.00000000f):arr[((uint8_t)(int16_t)(x)&3u)])))));
    }
    return (((x)<=(y))?bound((x)*(b)):bound((a)+(y)));
}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    union { float f; uint32_t u; } result;
    result.f = f(0.5f, 1.0f);
    ASSERT(result.u == 0x3edb6db7UL);
#endif
}
