/* bug-1824.c
   PIC16: casting a long variable to a __code pointer must set the CODE
   tag (0x80) in the pointer's MSB byte
*/

#include <testfwk.h>

__code const unsigned char *gp;

void
set_from_long (long v)
{
  gp = (__code const unsigned char *) v;
}

void
testBug1824 (void)
{
#if defined(__SDCC_pic14) || defined(__SDCC_pic16)
  long v;

  /* The original bug report: assignment from a long constant must keep
     address bits 16-20 in the tag byte (0x80 | 0x01 = 0x81). */
  gp = (__code const unsigned char *) 0x12000L;
  ASSERT (((unsigned char *) &gp)[0] == 0x00);
  ASSERT (((unsigned char *) &gp)[1] == 0x20);
  ASSERT (((unsigned char *) &gp)[2] == 0x81);

  /* 0x12000: LOW=0x00, HIGH=0x20, MSB = 0x80 | 0x01 = 0x81 */
  v = 0x12000L;
  set_from_long (v);
  ASSERT (((unsigned char *) &gp)[0] == 0x00);
  ASSERT (((unsigned char *) &gp)[1] == 0x20);
  ASSERT (((unsigned char *) &gp)[2] == 0x81);

  /* 0x123456: LOW=0x56, HIGH=0x34, MSB = 0x80 | 0x12 = 0x92 */
  v = 0x123456L;
  set_from_long (v);
  ASSERT (((unsigned char *) &gp)[0] == 0x56);
  ASSERT (((unsigned char *) &gp)[1] == 0x34);
  ASSERT (((unsigned char *) &gp)[2] == 0x92);
#endif
}
