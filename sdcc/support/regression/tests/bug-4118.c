/* Invalid constexpr parameters are checked in valdiag. These valid cases
   already pass on the baseline; recovery must not alter their behaviour. */
#include <testfwk.h>
#ifdef __SDCC
#pragma std_c23
#endif

#ifdef __SDCC
constexpr int offset = 3;
#endif
static int plain (int x)
{
  return x;
}
static int qualified (const int x)
{
  return x == 7;
}
static int registered (register int x)
{
  return x+1;
}
#ifdef __SDCC
static int local_constant (void)
{
  constexpr int y = 5;
  return y;
}
static int global_constant (void)
{
  return offset;
}
#endif
typedef int *P;
typedef int F (void);
typedef int (*PF)(void);
static int dereference (P p)
{
  return *p;
}
static int callback (void)
{
  return 19;
}
static int invoke (F p)
{
  return p ();
}
static int invoke_pointer (PF p)
{
  return p ();
}
void
testValidParameterValues (void)
{
  int x = 17;
  /* Ordinary pointer and function typedef parameters must still dereference
     and call correctly; only an invalid constexpr marker is discarded. */
  ASSERT (dereference (&x) == 17);
  ASSERT (invoke (callback) == 19);
  ASSERT (invoke_pointer (callback) == 19);
  /* Plain, const and register parameters retain their values. */
  ASSERT (plain (7) == 7);
  ASSERT (qualified (7) == 1);
  ASSERT (qualified (8) == 0);
  ASSERT (registered (7) == 8);
#ifdef __SDCC
  /* Valid local and file-scope constexpr objects still supply their values. */
  ASSERT (local_constant () == 5);
  ASSERT (global_constant () == 3);
#endif
}
