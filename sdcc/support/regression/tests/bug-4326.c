/* Bug #4326: aggregate argument pushes must preserve live pointer registers.
   Keep several aggregate copies and calls together. Reducing register
   pressure can leave a free pointer register and hide the faulty save. */
#include <testfwk.h>

#if defined(__SDCC_mcs51) && defined(__SDCC_STACK_AUTO)
#define N 5
static unsigned char calls;
struct Large
{
  unsigned char member[N];
};

static struct Large
selectLarge(int condition, struct Large a, struct Large b)
{
  /* Returning an aggregate supplies an address that can need a scratch register. */
  if (condition)
    return a;
  return b;
}

static struct Large
makeLarge(unsigned char first)
{
  struct Large result;
  unsigned char i;
  ++calls;
  for (i = 0; i < sizeof result.member; ++i)
    result.member[i] = first + i;
  return result;
}

static unsigned char
lastMember(struct Large value)
{
  return value.member[N-1];
}
#endif

void
testAggregateArgumentPush(void)
{
#if defined(__SDCC_mcs51) && defined(__SDCC_STACK_AUTO)
  int condition;
  struct Large a;
  struct Large b;
  struct Large r;
  unsigned char i;

  for (i = 0; i < sizeof a.member; ++i)
    {
      a.member[i] = 10 + i;
      b.member[i] = 30 + i;
    }

  for (condition = 0; condition < 2; ++condition)
    {
      r = selectLarge(condition, a, b);
      for (i = 0; i < sizeof r.member; ++i)
        {
          ASSERT(r.member[i] == (condition ? a.member[i] : b.member[i]));
        }

      /* Assignment, member access and argument passing use the same value. */
      if (condition)
        r = a;
      else
        r = b;
      ASSERT(r.member[N-1] == (condition ? 9+N : 29+N));
      ASSERT(selectLarge(condition, a, b).member[N-1] == (condition ? 9+N : 29+N));
      ASSERT(lastMember(selectLarge(condition, a, b)) == (condition ? 9+N : 29+N));

      /* Both branches must preserve the caller addresses across a call. */
      calls = 0;
      if (condition)
        r = makeLarge(10);
      else
        r = makeLarge(30);
      ASSERT(calls == 1);
      ASSERT(r.member[N-1] == (condition ? 9+N : 29+N));

      /* Argument passing must preserve the caller's live addresses. */
      if (condition)
        r = a;
      else
        r = b;
      r.member[0] = 99;
      ASSERT(a.member[0] == 10);
      ASSERT(b.member[0] == 30);
    }
#endif
}
