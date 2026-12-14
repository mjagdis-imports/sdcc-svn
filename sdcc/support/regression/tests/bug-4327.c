/* An automatic flexible member needs backing storage for its initialiser. */
#include <testfwk.h>

#ifdef __SDCC
#pragma std_sdcc99

struct Tail
{
  unsigned int tag;
  unsigned int data[];
};
#endif

void
testAutomaticFlexibleTail (void)
{
#ifdef __SDCC
  volatile struct Tail a = { 11, { 0x1234, 0x2345, 0x3456 } };
  volatile struct Tail b = { 22, { 0x4567 } };

  ASSERT (a.tag == 11);
  ASSERT (a.data[0] == 0x1234);
  ASSERT (a.data[1] == 0x2345);
  ASSERT (a.data[2] == 0x3456);
  ASSERT (b.tag == 22);
  ASSERT (b.data[0] == 0x4567);
  ASSERT (sizeof a == sizeof b);
#endif
}

void
testAutomaticFlexibleString (void)
{
#ifdef __SDCC
  struct Text
  {
    char tag;
    char data[];
  };
  volatile struct Text a = { 'x', "abc" };
  volatile char other = 'y';

  ASSERT (a.tag == 'x');
  ASSERT (a.data[0] == 'a');
  ASSERT (a.data[1] == 'b');
  ASSERT (a.data[2] == 'c');
  ASSERT (a.data[3] == '\0');
  ASSERT (other == 'y');
#endif
}
