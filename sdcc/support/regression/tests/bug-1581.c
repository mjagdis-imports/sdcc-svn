/* bug-1581.c
   PIC16: casting the address of a code-space variable to a generic
   pointer must set the CODE tag (0x80) in the pointer's MSB byte, not
   the DATA tag (0x00).  A wrong tag causes generic-pointer stores (e.g.
   via _gptrput1) to target data space instead of code space, corrupting
   memory such as the stack.
*/

#include <testfwk.h>

const __code unsigned char code_var;

void
testBug1581 (void)
{
#if defined(__SDCC_mcs51) || defined(__SDCC_ds390) || defined(__SDCC_pic14) || defined(__SDCC_pic16)
  unsigned char x = code_var;        /* keep the variable alive */
  unsigned char *p = (unsigned char *) &code_var;
  unsigned char *pp = (unsigned char *) &p;
  ASSERT (pp[sizeof (p) - 1] == 0x80);
#endif
}
