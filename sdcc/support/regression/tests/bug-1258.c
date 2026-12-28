/* bug-1258.c */

#include <testfwk.h>

#include <stdio.h>
#include <string.h>

void
testBug1258 (void)
{
  char buf[24];

  unsigned int u1 = 0xFFFF;
  unsigned int u2 = 0x8000;
  unsigned int u3 = 0xABCD;
  int s1 = -1;
  int s2 = -32768;
  unsigned char c1 = 200;
  signed char sc1 = -56;
  unsigned long ul1 = 0xFFFFFFFFUL;
  long l1 = -1L;

  /* unsigned int via %u: no sign extension */
  sprintf (buf, "%u", u1);
  ASSERT (!strcmp (buf, "65535"));
  sprintf (buf, "%u", u2);
  ASSERT (!strcmp (buf, "32768"));
  sprintf (buf, "%u", u3);
  ASSERT (!strcmp (buf, "43981"));

  /* signed int via %d: still sign-extends */
  sprintf (buf, "%d", s1);
  ASSERT (!strcmp (buf, "-1"));
  sprintf (buf, "%d", s2);
  ASSERT (!strcmp (buf, "-32768"));

  /* unsigned char via %u / %hu */
  sprintf (buf, "%u", (unsigned int) c1);
  ASSERT (!strcmp (buf, "200"));
  sprintf (buf, "%hu", c1);
  ASSERT (!strcmp (buf, "200"));

  /* signed char / short via %hd */
  sprintf (buf, "%hd", sc1);
  ASSERT (!strcmp (buf, "-56"));
  sprintf (buf, "%hd", (short) -32768);
  ASSERT (!strcmp (buf, "-32768"));

  /* long via %lu / %ld */
  sprintf (buf, "%lu", ul1);
  ASSERT (!strcmp (buf, "4294967295"));
  sprintf (buf, "%ld", l1);
  ASSERT (!strcmp (buf, "-1"));
}
