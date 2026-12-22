/* bug-2011.c
   PIC16: initializing a generic pointer from the address of a struct
   member or array element must use the storage class of the enclosing
   object for the pointer tag: __code objects get the CODE tag (0x80),
   data objects the DATA tag (0x00).  Previously the tag was derived
   from the (unqualified) member type, so data members wrongly got the
   CODE tag and a spurious "unknown storage class" message was printed
   to stderr for both cases.
*/

#include <testfwk.h>

__code const struct {
  unsigned char a;
  unsigned char b;
} codes = { 1, 2 };

struct {
  unsigned char a;
  unsigned char b;
} datas = { 3, 4 };

__code const unsigned char code_arr[4] = { 1, 2, 3, 4 };
unsigned char data_arr[4] = { 5, 6, 7, 8 };

unsigned const char *p_code_mem = &codes.a;
unsigned char *p_data_mem = &datas.b;
unsigned const char *p_code_arr = &code_arr[2];
unsigned char *p_data_arr = &data_arr[1];

/* byte 2 of a 3-byte generic pointer is the tag byte */
#define TAG(p) (((unsigned char *) (void *) &(p))[2])

void
testBug2011 (void)
{
#if defined(__SDCC_mcs51) || defined(__SDCC_pic14) || defined(__SDCC_pic16)
  ASSERT (TAG (p_code_mem) == 0x80);
  ASSERT (TAG (p_code_arr) == 0x80);
#if defined(__SDCC_pic14) || defined(__SDCC_pic16)
  ASSERT (TAG (p_data_mem) == 0x00);
  ASSERT (TAG (p_data_arr) == 0x00);
#endif
#endif
}
