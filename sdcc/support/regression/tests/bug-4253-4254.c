/* Restoring saved registers must preserve a call result used as a condition. */
#include <testfwk.h>

static volatile unsigned char digits[4] = {0, 0, 5, 7};
static volatile unsigned int words[4] = {0x0100, 0, 1, 0};
static volatile unsigned int seen;

static unsigned char
digitAt (unsigned char k)
{
  return digits[k];
}

#ifdef SDCC_PDK
/* PDK requires reentrant functions for indirect calls with arguments. */
#define PDK_REENTRANT __reentrant
#else
#define PDK_REENTRANT
#endif

static unsigned int
wordAt (unsigned char k) PDK_REENTRANT
{
  return words[k];
}

static unsigned int (*volatile readWord) (unsigned char) PDK_REENTRANT = wordAt;

static unsigned char
firstDigit (void)
{
  unsigned char i;
  for (i = 0; i < 3; ++i)
    if (digitAt (i))
      break;
  return i;
}

static void
useWords (unsigned int a, unsigned int b)
{
  seen = a ^ b;
}

static unsigned char
directWord (unsigned int a, unsigned int b)
{
  if (!wordAt (1))
    return 0;
  useWords (a, b);
  return 1;
}

static unsigned char
indirectWord (unsigned int a, unsigned int b)
{
  if (!readWord (1))
    return 0;
  useWords (a, b);
  return 1;
}

void
testXstackCallCondition (void)
{
  /* The loop counter is live across the call and is not the result. */
  ASSERT (firstDigit () == 2);

  /* The zero result must survive restoring both saved registers. */
  seen = 0;
  words[1] = 0;
  ASSERT (directWord (0x1234, 0x5678) == 0);
  ASSERT (seen == 0);
  seen = 0;
  ASSERT (indirectWord (0x1234, 0x5678) == 0);
  ASSERT (seen == 0);

  /* A result with only its high byte set must also survive the restore. */
  words[1] = 0x0100;
  ASSERT (directWord (0, 0x5678) == 1);
  ASSERT (seen == 0x5678);
  seen = 0;
  ASSERT (indirectWord (0, 0x5678) == 1);
  ASSERT (seen == 0x5678);
}
