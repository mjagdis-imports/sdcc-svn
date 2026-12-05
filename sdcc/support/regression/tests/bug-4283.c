/* bug-4283.c
   Compilation regression reproducer for bug 4283.
 */

#include <testfwk.h>

#include <stdint.h>

#if 0 // Bug not yet fixed
uint16_t f(uint16_t a,uint16_t b){uint16_t x=a,y=b;uint16_t arr[4]={a,b,(uint16_t)(a^b),(uint16_t)(a+b)};uint16_t *p=arr;if(((((uint16_t)((y)^(b))))<=(x))){y=b;}else{p[(16u)&3u]=a;}x=((uint16_t)((256u)%(((31u)|1u))));return ((uint16_t)((p[(60867u)&3u])+(((uint16_t)(-(uint32_t)(32767u))))));}
#endif

void
testBug (void)
{
#if 0 // Bug not yet fixed
    (void)f(0, 0);
#endif
}
