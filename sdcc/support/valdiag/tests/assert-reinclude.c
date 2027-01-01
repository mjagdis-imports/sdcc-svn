/* Test that the assertion macro observes NDEBUG on each inclusion. */

#ifdef TEST1
#undef NDEBUG
#include <assert.h>

#define NDEBUG
#include <assert.h>
void f (void)
{
  assert (undeclared); /* Not evaluated. */
}
#endif

#ifdef TEST2
#define NDEBUG
#include <assert.h>

#undef NDEBUG
#include <assert.h>
void f (void)
{
  assert (undeclared); /* ERROR */
}
#endif

#ifdef TEST3
#pragma std_c11
#define NDEBUG
#include <assert.h>
static_assert (1, "Available even when NDEBUG is defined");
static_assert (0, "Static assertions remain active"); /* WARNING */
#endif
