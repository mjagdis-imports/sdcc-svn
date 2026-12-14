/* Test type-based aliasing and whether indirect writes preserve
   or invalidate known non-null pointer values. */
#include <testfwk.h>
#include <stddef.h>
#include <string.h>

#ifndef __SDCC // We cannot assume _Optional support on host compiler.
#define _Optional
#endif

#pragma strictaliasing

static int
store_and_read (_Optional int *p, int *q)
{
  if (!p)
    return 0;
  *p = 1;
  *q = 2;
  return *p;
}

/* Both pointers designate the same int even though one points to
   a type qualified with _Optional. */
void
testOptionalAlias (void)
{
  int n;
  ASSERT (store_and_read (&n, &n) == 2);
}

static int
after_float_pointer_store (_Optional int **p, _Optional float **q)
{
  if (!*p)
    return -1;
  *q = NULL;
  return *p == NULL;
}

static int
after_byte_stores (_Optional int **p, unsigned char *dst,
                   const unsigned char *src)
{
  if (!*p)
    return -1;
  // Copy the pointer representation through unsigned char lvalues.
  for (size_t i = 0; i < sizeof *p; ++i)
    dst[i] = src[i];
  return *p == NULL;
}

static int
after_plain_char_stores (_Optional int **p, char *dst,
                         const char *src)
{
  if (!*p)
    return -1;
  // Copy the pointer representation through char lvalues.
  for (size_t i = 0; i < sizeof *p; ++i)
    dst[i] = src[i];
  return *p == NULL;
}

static int
after_signed_char_stores (_Optional int **p, signed char *dst,
                          const signed char *src)
{
  if (!*p)
    return -1;
  // Copy the pointer representation through signed char lvalues.
  for (size_t i = 0; i < sizeof *p; ++i)
    dst[i] = src[i];
  return *p == NULL;
}

/* An indirect write to an incompatible pointer object cannot change p.
   Writes through any of the three character types can change p. */
void
testPointerStores (void)
{
  int i;
  float f;
  _Optional int *p = &i, *nullp = NULL;
  _Optional float *q = &f;

  ASSERT (after_float_pointer_store (&p, &q) == 0);
  ASSERT (q == NULL);
  ASSERT (after_byte_stores (&p, (unsigned char *)&p,
                             (const unsigned char *)&nullp) == 1);
  p = &i;
  ASSERT (after_plain_char_stores (&p, (char *)&p,
                                  (const char *)&nullp) == 1);
  p = &i;
  ASSERT (after_signed_char_stores (&p, (signed char *)&p,
                                   (const signed char *)&nullp) == 1);
  ASSERT (p == NULL);
}

static int
after_memcpy (_Optional int **p, void *dst)
{
  _Optional int *nullp = NULL;
  if (!*p)
    return -1;
  memcpy (dst, &nullp, sizeof nullp);
  return *p == NULL;
}

static int
after_memmove (_Optional int **p, void *dst)
{
  _Optional int *nullp = NULL;
  if (!*p)
    return -1;
  memmove (dst, &nullp, sizeof nullp);
  return *p == NULL;
}

/* Both library calls copy the representation of a null pointer into p.
   The reload must not retain the earlier non-null fact. */
void
testPointerCopies (void)
{
  int i;
  _Optional int *p = &i;
  ASSERT (after_memcpy (&p, &p) == 1);
  ASSERT (p == NULL);
  p = &i;
  ASSERT (after_memmove (&p, &p) == 1);
  ASSERT (p == NULL);
}
