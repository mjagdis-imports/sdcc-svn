/* bug-1747.c
   PIC16: post-decrement in a loop condition, e.g. while (val-- > 0),
   must test the OLD value.
*/
#include <testfwk.h>

void
testBug (void)
{
  unsigned char val;
  unsigned int count;

  /* the exact pattern from the bug report */
  val = 16;
  count = 0;
  while (val-- > 0)
    count++;
  ASSERT (count == 16);
  ASSERT (val == 0xFF); /* wrapped on the final post-decrement */

  /* the for-loop form, which the reporter said worked */
  val = 16;
  count = 0;
  for (; val > 0; val--)
    count++;
  ASSERT (count == 16);
  ASSERT (val == 0);

  /* post-decrement condition with a wider type */
  {
    long lval = 4;
    count = 0;
    while (lval-- > 0)
      count++;

    ASSERT (count == 4);
  }

  /* post-decrement as array index */
  {
    unsigned char arr[4] = { 10, 20, 30, 40 };
    unsigned char idx = 4;
    unsigned int sum = 0;
    while (idx-- > 0)
      sum += arr[idx];
    ASSERT (sum == 100);
  }
}
