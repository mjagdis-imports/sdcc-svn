/* Bug #4267. Nested designators after a whole-structure initialiser. */
#include <testfwk.h>

#pragma std_c11

/* Some host compilers discard the earlier structure expression (DR 413). */

struct pair { int x, y; };
union named { struct pair p; int other; };
union promoted { struct { struct pair p; }; int other; };
struct enclosing { struct pair p; };

void
test_selected_union_member (void)
{
  struct pair initial = {1, 2};
  union named u = {.p = initial, .p.y = 7};

#ifdef __SDCC
  ASSERT (u.p.x == 1);
#endif
  ASSERT (u.p.y == 7);
}

void
test_promoted_union_member (void)
{
  struct pair initial = {1, 2};
  union promoted u = {.p = initial, .p.y = 7};

#ifdef __SDCC
  ASSERT (u.p.x == 1);
#endif
  ASSERT (u.p.y == 7);
}

void
test_enclosing_structure (void)
{
  struct pair initial = {1, 2};
  struct enclosing s = {initial, .p.y = 7};

#ifdef __SDCC
  ASSERT (s.p.x == 1);
#endif
  ASSERT (s.p.y == 7);
}

struct nested { struct pair pairs[3]; struct pair tail; };
union array_member { struct nested n; int other; };

static unsigned calls;

static inline struct nested *
source (struct nested *p)
{
  ++calls;
  return p;
}

void
test_array_element (void)
{
  struct nested initial = {{{1, 2}, {3, 4}, {5, 6}}, {7, 8}};
  calls = 0;
  union array_member u = {.n = *source (&initial), .n.pairs[1].y = 9, .n.pairs[1].x = 10,
                          .n.tail = {.y = 11}};

#ifdef __SDCC
  ASSERT (calls == 1);
  ASSERT (u.n.pairs[0].x == 1);
  ASSERT (u.n.pairs[0].y == 2);
  ASSERT (u.n.pairs[2].x == 5);
  ASSERT (u.n.pairs[2].y == 6);
#endif
  ASSERT (u.n.pairs[1].x == 10);
  ASSERT (u.n.pairs[1].y == 9);
  ASSERT (u.n.tail.x == 0);
  ASSERT (u.n.tail.y == 11);
}
