/* A scalar condition can be more than 255 bytes from the stack pointer. */
#include <testfwk.h>

/* Some targets cannot accommodate a 264-byte automatic array. */
#if !defined(SDCC_PDK) && !defined(SDCC_MOS) && \
!defined(__SDCC_mcs51) && !defined(__SDCC_pic14) && \
!defined(__SDCC_pic16)
#define TEST_LARGE_STACK

static volatile unsigned char value;

static unsigned char
readValue(void)
{
  return value;
}

static _Bool
checkInt(int flag) __reentrant
{
  volatile int condition = flag;
  volatile unsigned char pad[264];

  /* Zero the bytes that an incorrectly shortened displacement would read. */
  pad[8] = pad[9] = 0;
  return readValue() == (condition ? 11 : 22);
}

static _Bool
checkChar(unsigned char flag) __reentrant
{
  volatile unsigned char condition = flag;
  volatile unsigned char pad[264];

  pad[8] = 0;
  return readValue() == (condition ? 11 : 22);
}
#endif

void
testLargeStackOffset(void)
{
#ifdef TEST_LARGE_STACK
  value = 22;
  ASSERT(checkInt(0));
  ASSERT(checkChar(0));
  value = 11;
  ASSERT(checkInt(1));
  ASSERT(checkInt(0x100));
  ASSERT(checkChar(1));
#endif
}
