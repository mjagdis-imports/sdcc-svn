/* Inlining a call must preserve the caller's binding for a local
   referenced both in an argument expression and in a struct assignment.
*/

#include <testfwk.h>

#ifdef __SDCC
typedef struct { int x; } Context;
typedef struct { int tag; Context context; } Record;

_Optional void *allocate (unsigned int);
void report (void);
_Optional int *next (Record *);

static inline _Optional void *
optAlloc (unsigned int n)
{
  return allocate (n);
}

static inline int
check (_Optional int *err)
{
  if (err)
    report ();
  return err != 0;
}

_Optional Record *
makeRecord (const Context *c)
{
  _Optional Record *const p = optAlloc (sizeof *p);
  if (!p)
    {
      report ();
      return 0;
    }

  *p = (Record){ .tag = 0, .context = *c };
  if (!check (next (&*p)))
    return p;
  return 0;
}

static Record record;
static int reports, seen;
static _Bool failAllocation;

_Optional void *
allocate (unsigned int n)
{
  if (failAllocation || n != sizeof record)
    return 0;
  return &record;
}

void
report (void)
{
  ++reports;
}

_Optional int *
next (Record *p)
{
  seen = p->context.x;
  return 0;
}
#endif

void
testInlineArgumentScope (void)
{
#ifdef __SDCC
  Context c = { 123 };
  _Optional Record *p;

  /* The copy and the inlined call must use the same allocated record. */
  record.tag = 45;
  record.context.x = 67;
  p = makeRecord (&c);
  ASSERT (p == &record);
  ASSERT (record.tag == 0);
  ASSERT (record.context.x == 123);
  ASSERT (seen == 123);
  ASSERT (reports == 0);

  /* On allocation failure there is no record or call to next. */
  failAllocation = 1;
  seen = 0;
  p = makeRecord (&c);
  ASSERT (!p);
  ASSERT (seen == 0);
  ASSERT (reports == 1);
#endif
}
