/*
   bug-2487.c

   PIC16: packRegsForAssign() packed a parameter store
   (_pNameA = p1) back into the parameter's RECEIVE, moving the
   write before an intervening call.  When the callee (resetName)
   writes the same globals, the assignments were clobbered.
   The call must stay before the assignments.
*/

#include <testfwk.h>

static char *bug2487_pNameA;
static char *bug2487_pNameB;
static char *bug2487_pNameC;
static char *bug2487_pNameD;

static void
bug2487_resetName (void)
{
  bug2487_pNameA = (char *) 0;
  bug2487_pNameB = (char *) 0;
  bug2487_pNameC = (char *) 0;
  bug2487_pNameD = (char *) 0;
}

static void
bug2487_setName (char *p1, char *p2, char *p3)
{
  bug2487_resetName ();
  bug2487_pNameA = p1;
  bug2487_pNameB = p2;
  bug2487_pNameC = p3;
}

static char bug2487_alfred[] = "alfred";
static char bug2487_bert[] = "bert";
static char bug2487_carly[] = "carly";

void
testBug (void)
{
  bug2487_setName (bug2487_alfred, bug2487_bert, bug2487_carly);
  ASSERT (bug2487_pNameA == bug2487_alfred);
  ASSERT (bug2487_pNameB == bug2487_bert);
  ASSERT (bug2487_pNameC == bug2487_carly);
  ASSERT (bug2487_pNameD == (char *) 0);

  bug2487_resetName ();
  ASSERT (bug2487_pNameA == (char *) 0);
  ASSERT (bug2487_pNameB == (char *) 0);
  ASSERT (bug2487_pNameC == (char *) 0);
}

