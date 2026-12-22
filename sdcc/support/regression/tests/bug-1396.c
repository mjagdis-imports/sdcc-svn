/* bug-1396.c
   PIC16: reusing a __data pointer for different rows of a two-dimensional
   array must initialize each row at the correct address.
*/

#include <testfwk.h>

#if !defined(__SDCC_pic14) && !defined(__SDCC_pic16)
#define __data
#endif

static unsigned char data[8][8];

void
testBug1396 (void)
{
  unsigned char row;
  unsigned char col;
  unsigned char expected;
  unsigned char __data *p;

  for (row = 0; row < 8; ++row)
    for (col = 0; col < 8; ++col)
      data[row][col] = 0;

  p = data[1];
  row = 8;
  do {
    *p++ = 0x01;
  } while (--row);

  p = data[4];
  row = 8;
  do {
    *p++ = 0x80;
  } while (--row);

  for (row = 0; row < 8; ++row) {
    expected = row == 1 ? 0x01 : row == 4 ? 0x80 : 0x00;
    for (col = 0; col < 8; ++col)
      ASSERT (data[row][col] == expected);
  }
}
