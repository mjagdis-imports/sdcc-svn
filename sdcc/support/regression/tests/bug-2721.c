/* bug-2721.c
   A function returning a 1-bit bool bit-field member must return the
   bit's value, not always true. The normalization of the bool result
   must be (x != 0) ? 1 : 0.
*/

#include <testfwk.h>

#include <stdbool.h>

struct timer_entry
{
  unsigned char eventType : 4;
  unsigned char state     : 1;
  bool          flag      : 1;
  unsigned int  period;
};

struct timer_entry g_timerEntries[2];

bool TimerFlagRaised (unsigned char i)
{
  return (g_timerEntries[i].flag);
}

void
testBug2721 (void)
{
  g_timerEntries[0].eventType = 0xF;
  g_timerEntries[0].state = 1;
  g_timerEntries[0].flag = 0;
  g_timerEntries[1].eventType = 0;
  g_timerEntries[1].state = 0;
  g_timerEntries[1].flag = 0;

  ASSERT (TimerFlagRaised (0) == 0);
  ASSERT (TimerFlagRaised (1) == 0);

  g_timerEntries[0].flag = 1;
  ASSERT (TimerFlagRaised (0) == 1);
  ASSERT (TimerFlagRaised (1) == 0);

  g_timerEntries[1].flag = 1;
  ASSERT (TimerFlagRaised (1) == 1);
  ASSERT (TimerFlagRaised (0) == 1);

  /* neighbouring bit-fields must not be corrupted */
  ASSERT (g_timerEntries[0].eventType == 0xF);
  ASSERT (g_timerEntries[0].state == 1);
  ASSERT (g_timerEntries[1].eventType == 0);
  ASSERT (g_timerEntries[1].state == 0);
}