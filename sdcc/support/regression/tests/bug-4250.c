/* Returning an aggregate through an address must copy its value. */
#include <testfwk.h>

struct Pair
{
  unsigned char x, y;
};

static struct
{
  unsigned char prefix;
  struct Pair pair;
} wrapped = {91, {12, 34}};

static union
{
  unsigned char padding[3];
  struct Pair pair;
} choice;

static struct Pair pairs[] = {{56, 78}, {90, 23}};
static unsigned char evaluations;

static struct Pair
returnMember (void)
{
  /* Return the member, not the bytes at the start of its container. */
  return wrapped.pair;
}

static const struct Pair *
pointer (const struct Pair *p)
{
  ++evaluations;
  return p;
}

static struct Pair
returnDeref (const struct Pair *p)
{
  /* A computed pointer must be evaluated once and its pointee copied. */
  return *pointer (p);
}

static struct Pair
returnUnionMember (void)
{
  /* A structure member of a union also arrives as an address. */
  return choice.pair;
}

static struct Pair
returnArrayElement (unsigned char i)
{
  /* The subscript selects the aggregate whose contents are returned. */
  return pairs[i];
}

void
testAggregateReturn (void)
{
  struct Pair r;

  r = returnMember ();
  ASSERT (r.x == 12 && r.y == 34);

  evaluations = 0;
  r = returnDeref (&pairs[0]);
  ASSERT (r.x == 56 && r.y == 78);
  ASSERT (evaluations == 1);

  choice.pair.x = 45;
  choice.pair.y = 67;
  r = returnUnionMember ();
  ASSERT (r.x == 45 && r.y == 67);

  r = returnArrayElement (1);
  ASSERT (r.x == 90 && r.y == 23);
}
