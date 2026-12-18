/* bug-4034.c
   Tests for absence of the following issues IF compiled with debug output
   enabled, and otherwise acts as a sanity check for the implementation.

   1. NULL pointer dereference crash when using --c1mode with --debug
   2. Missing --c1mode-src CLI option for specifying source filename in DWARF
   3. FATAL crash "unhandled base type" when using _BitInt types with --debug

   See test-c1mode-debug.py for a specialized test.
*/

#include <testfwk.h>
#include <stdint.h>

#if __SDCC_BITINT_MAXWIDTH >= 33
// Test various _BitInt types that exercise dwTagFromType() DWARF generation
_BitInt(7) g7(_BitInt(7) x) {
  return x + 1;
}

unsigned _BitInt(33) g33(unsigned _BitInt(33) x) {
  return x * 2;
}

struct S {
  _BitInt(9) x;
  unsigned _BitInt(17) y : 9;
};

int use_struct(struct S *p) {
  return (int)p->x + (int)p->y;
}

void testBug(void) {
  _BitInt(7) a = 5;
  ASSERT(g7(a) == 6);

  unsigned _BitInt(33) b = 100;
  ASSERT(g33(b) == 200);

  struct S s;
  s.x = 10;
  s.y = 20;
  ASSERT(use_struct(&s) == 30);
}

#else

// Fallback for targets without _BitInt support
void testBug(void) {
  ASSERT(1);
}

#endif
