/*
   bug-2571.c

   PIC16: static initialisation of an array of structs containing
   function pointers produced a truncated table.
*/

#include <testfwk.h>

static unsigned char vxx (void)
{
  return 0x11;
}

static unsigned char cxx (void)
{
  return 0x22;
}

static unsigned char lecho (void)
{
  return 0x33;
}

static unsigned char xlecho (void)
{
  return 0x44;
}

typedef struct
{
  unsigned char (*fp) (void);
  unsigned char (*fp2) (void);
} xx_t;

const xx_t serbef[] =
{
  { vxx, cxx },
  { lecho, cxx },
  { vxx, xlecho },
  { vxx, vxx },
  { cxx, vxx }
};

void
testBug (void)
{
  ASSERT (serbef[0].fp () == 0x11);
  ASSERT (serbef[0].fp2 () == 0x22);
  ASSERT (serbef[1].fp () == 0x33);
  ASSERT (serbef[1].fp2 () == 0x22);
  ASSERT (serbef[2].fp () == 0x11);
  ASSERT (serbef[2].fp2 () == 0x44);
  ASSERT (serbef[3].fp () == 0x11);
  ASSERT (serbef[3].fp2 () == 0x11);
  ASSERT (serbef[4].fp () == 0x22);
  ASSERT (serbef[4].fp2 () == 0x11);
}

