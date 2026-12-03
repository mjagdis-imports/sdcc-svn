/*
   bug-2747.c
*/

#include <testfwk.h>

#ifdef __SDCC_mcs51
struct {
 unsigned char ep_0_out_buf[2][8];
} ep_buffers;

struct ep0 {
 unsigned char * out;
};

struct ep0 ep0_buf = { ep_buffers.ep_0_out_buf[0] };
#endif

void testBug(void)
{
  ASSERT(1);
}
