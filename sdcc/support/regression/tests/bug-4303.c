/* bug-4303.c
   Compilation regression reproducer for bug 4303.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed for z80, test also hangs pdk14
typedef uint64_t V;
typedef uint64_t U;typedef uint64_t C;
uint64_t f(uint64_t a,uint64_t b){V x=a,y=b;V arr[4]={a,b,((V)((C)(U)a^(C)(U)b)),((V)((C)(U)a+(C)(U)b))};V *p=arr;p[((uint8_t)(((V)(((C)(U)(p[((uint8_t)(((V)7ULL ))&3u)]))<<(((C)(U)(x)&63u)))))&3u)]=((V)(((C)(U)(b))+((C)(U)(p[((uint8_t)(((V)7ULL ))&3u)]))));if(((((V)((uint32_t)(((V)(((C)(U)(p[((uint8_t)(x)&3u)]))*((C)(U)(((V)((uint8_t)(x)))))))))))<=(((V)(((C)(U)(((V)(((C)(U)(((V)((uint8_t)(((V)255ULL ))))))|((C)(U)(p[((uint8_t)(x)&3u)]))))))>>(((C)(U)(((V)(~(C)(U)(((V)0ULL )))))&63u))))))){p[((uint8_t)(((V)(((C)(U)((((a)==(b))?((V)0ULL ):((V)18446744073709551615ULL ))))%(((C)(U)(((V)(((C)(U)(y))<<(((C)(U)(p[((uint8_t)(b)&3u)])&63u)))))|1u)))))&3u)]=((V)((uint32_t)(((V)(((C)(U)(((V)(((C)(U)(p[((uint8_t)(((V)7ULL ))&3u)]))<<(((C)(U)(((V)255ULL ))&63u))))))^((C)(U)((((b)>(p[((uint8_t)(b)&3u)]))?a:((V)256ULL )))))))));}else{p[((uint8_t)(((V)(((C)(U)(((V)(((C)(U)(((V)0ULL )))%(((C)(U)(p[((uint8_t)(x)&3u)])|1u))))))^((C)(U)(((V)(((C)(U)(x))^((C)(U)(((V)12687743756072201180ULL ))))))))))&3u)]=((V)(((C)(U)(y))&((C)(U)(p[((uint8_t)(x)&3u)]))));}x=p[((uint8_t)(y)&3u)];return ((V)1ULL );}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed for z80, test also hangs pdk14
    (void)f(0, 0);
#endif
}

