/* bug-4452.c
   Rotating bytes on the stack must not corrupt a cached stack address.
 */

#include <testfwk.h>

#pragma std_c23
#pragma opt_code_size

#if __STDC_VERSION__ > 202311L || defined (__SDCC)
#include <stdbit.h>
#endif

void
testBug (void)
{
#if __STDC_VERSION__ > 202311L || defined (__SDCC)
  volatile unsigned char a = 0xa5, b = 0x55;

  a = stdc_rotate_right_uc (a, 1);
  b = stdc_rotate_right_uc (b, 1);

  ASSERT (a == 0xd2);
  ASSERT (b == 0xaa);
#endif
}
