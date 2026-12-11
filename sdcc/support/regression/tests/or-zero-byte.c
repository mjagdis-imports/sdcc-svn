/* or-zero-byte.c
   The low byte of the left operand of | is known to be 0, so the low
   byte of the result is a copy of the right operand's low byte. The
   high byte of the result has the bits of both operands.
 */

#include <testfwk.h>

unsigned short bench (short seed, unsigned short crc);
unsigned short crcu16 (unsigned short newval, unsigned short crc);

unsigned int low = 0x0080;

/* The right operand is a constant. */
short
calcConst (short *pdata, unsigned short *crc)
{
  short data = *pdata;
  short retval;

  if ((data >> 7) & 1)
    return data & 0x007f;
  if ((data & 7) == 0)
    retval = bench (data, *crc);
  else
    retval = data;
  *crc = crcu16 (retval, *crc);
  retval &= 0x007f;
  *pdata = ((unsigned int) data & 0xff00) | 0x0080 | retval;
  return retval;
}

/* The right operand is an object in memory. */
short
calcObject (short *pdata, unsigned short *crc)
{
  short data = *pdata;
  short retval;

  if ((data >> 7) & 1)
    return data & 0x007f;
  if ((data & 7) == 0)
    retval = bench (data, *crc);
  else
    retval = data;
  *crc = crcu16 (retval, *crc);
  retval &= 0x007f;
  *pdata = ((unsigned int) data & 0xff00) | low | retval;
  return retval;
}

unsigned short
bench (short seed, unsigned short crc)
{
  return seed + crc;
}

unsigned short
crcu16 (unsigned short newval, unsigned short crc)
{
  return newval ^ crc;
}

unsigned short gcrc;

void
testConst (void)
{
  short d = 0x1234;

  ASSERT (calcConst (&d, &gcrc) == 0x34);
  ASSERT (d == 0x12b4);
}

void
testObject (void)
{
  short d = 0x1234;

  ASSERT (calcObject (&d, &gcrc) == 0x34);
  ASSERT (d == 0x12b4);
}
