/* Aggregate conditional expressions must produce complete values. */
#include <testfwk.h>

#if !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15) && !(defined(__SDCC_mcs51) && (defined(__SDCC_MODEL_SMALL) || defined(__SDCC_MODEL_MEDIUM))) && !(defined(__SDCC_s08) && defined(__SDCC_STACK_AUTO)) && !(defined(__SDCC_mos6502) && defined(__SDCC_STACK_AUTO)) // Lack of memory
#define TEST_LARGE_AGGREGATES
#endif

struct Small
{
  unsigned char member;
};

#ifdef TEST_LARGE_AGGREGATES
struct Large
{
  unsigned char member[9];
};

union Value
{
  unsigned char member[9];
  unsigned long alignment;
};

static unsigned char calls;
#endif

static struct Small
selectSmall(int condition, struct Small a, struct Small b)
{
  /* The reported failure occurs when returning the selected structure. */
  return condition ? a : b;
}

#ifdef TEST_LARGE_AGGREGATES
static struct Large
selectLarge(int condition, struct Large a, struct Large b)
{
  /* Copy every byte, including bytes beyond the size of a pointer. */
  return condition ? a : b;
}

static union Value
selectUnion(int condition, union Value a, union Value b)
{
  return condition ? a : b;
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
  return value.member[8];
}
#endif

void
testAggregateConditional(void)
{
  struct Small sa = {11};
  struct Small sb = {22};
  struct Small sr;
  int condition;
#ifdef TEST_LARGE_AGGREGATES
  struct Large a;
  struct Large b;
  struct Large r;
  union Value ua;
  union Value ub;
  union Value ur;
  unsigned char i;

  for (i = 0; i < sizeof a.member; ++i)
    {
      a.member[i] = 10 + i;
      b.member[i] = 30 + i;
      ua.member[i] = 50 + i;
      ub.member[i] = 70 + i;
    }
#endif

  for (condition = 0; condition < 2; ++condition)
    {
      sr = selectSmall(condition, sa, sb);
      ASSERT(sr.member == (condition ? 11 : 22));

#ifdef TEST_LARGE_AGGREGATES
      r = selectLarge(condition, a, b);
      ur = selectUnion(condition, ua, ub);
      for (i = 0; i < sizeof r.member; ++i)
        {
          ASSERT(r.member[i] == (condition ? a.member[i] : b.member[i]));
          ASSERT(ur.member[i] == (condition ? ua.member[i] : ub.member[i]));
        }

      /* Assignment, member access and argument passing use the same value. */
      r = condition ? a : b;
      ASSERT(r.member[8] == (condition ? 18 : 38));
      ASSERT((condition ? a : b).member[8] == (condition ? 18 : 38));
      ASSERT(lastMember(condition ? a : b) == (condition ? 18 : 38));

      /* Evaluate only the selected call, including nested conditionals. */
      calls = 0;
      r = condition ? makeLarge(10) : makeLarge(30);
      ASSERT(calls == 1);
      ASSERT(r.member[8] == (condition ? 18 : 38));
      r = condition ? (condition ? a : b) : (condition ? b : a);
      ASSERT(r.member[8] == 18);

      /* The result has its own storage, even when selected from an lvalue. */
      r = condition ? a : b;
      r.member[0] = 99;
      ASSERT(a.member[0] == 10);
      ASSERT(b.member[0] == 30);
#endif
    }
}
