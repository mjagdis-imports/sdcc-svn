/* bug-1669.c
   PIC16: taking the address of a local array for a generic-pointer memcpy
   must preserve the data-space tag and copy to the array, not code space.
*/

#include <testfwk.h>
#include <string.h>

static unsigned char source[4] = { 1, 2, 3, 4 };

void
testBug1669 (void)
{
  unsigned char search[4];
  unsigned char i;

  for (i = 0; i < 4; ++i)
    search[i] = 0;

  memcpy (&search, source, 4);

  for (i = 0; i < 4; ++i)
    ASSERT (search[i] == source[i]);
}
