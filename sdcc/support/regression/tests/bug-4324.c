/* A byte store can change a previously checked pointer to null. */
#include <testfwk.h>
#include <stddef.h>

static int
clear_and_check (int **p, unsigned char *dst, const unsigned char *src)
{
  if (!*p)
    return -1;
  for (size_t i = 0; i < sizeof *p; ++i)
    dst[i] = src[i];
  return *p == NULL;
}

void
testPointerReload (void)
{
  int value;
  int *p = &value;
  int *nullp = NULL;

  ASSERT (clear_and_check (&p, (unsigned char *)&p,
                           (const unsigned char *)&nullp) == 1);
}
