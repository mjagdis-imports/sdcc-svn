/* bug-4332.c
   Signed 64-bit '/' and '%' through a constant-initialized local were
   folded with 32-bit truncation when CSE re-folded the i-Codes after
   constant propagation had made both operands literal, so the
   "y % K" term silently became zero (fixed in src/SDCCicode.c,
   operandOperation).  Separately, the bias of the signed power-of-two
   division sequence in geniCodeDivision overflowed the host int, so
   divisions like "a / 4611686018427387904LL" used a wrong bias
   (fixed in src/SDCCicode.c, geniCodeDivision).  The same folding
   path truncated GETABIT, GETBYTE and GETWORD to 32 bits as well.
*/

#include <testfwk.h>

/* The ticket's values.  |Y| < K, hence Y % K == Y and Y / K == 0. */
#define Y  (-936112570201091111LL)
#define K  4611686018427387904LL   /* 2^62 */
#define D  4294967296LL            /* 2^32 */

#if !defined(__SDCC_pic14) && !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15)
/* pic14 has no long long; pdk13/pdk14/pdk15 lack the memory for the
   runtime 64-bit division below (see bug-3601). */

/* Ticket shape: y is a const-init local, promoted to a literal by CSE. */
static long long
fmod (long long a)
{
  long long y = Y;
  return (a % K) - (y % K);
}

static long long
fdiv (long long a)
{
  long long y = Y;
  return (a / K) - (y / K);
}

/* Both operands at runtime: exercises the bias sequence of the signed
   power-of-two division with a shift count of 32. */
static long long
fbias (long long a, long long b)
{
  return (a / D) - (b / D);
}

static const long long va[] =
{
  0LL,
  5LL,
  -5LL,
  4611686018427387903LL,             /* K - 1 */
  -4611686018427387903LL,            /* -(K - 1) */
  4611686018427387909LL,             /* K + 5 */
  -4611686018427387909LL,            /* -(K + 5) */
  9223372036854775807LL,             /* LLONG_MAX */
  -9223372036854775807LL - 1LL,      /* LLONG_MIN */
};

/* Expected fmod (va[i]): (va[i] % K) - Y. */
static const long long ve[] =
{
  936112570201091111LL,
  936112570201091116LL,
  936112570201091106LL,
  5547798588628479014LL,
  -3675573448226296792LL,
  936112570201091116LL,
  936112570201091106LL,
  5547798588628479014LL,
  936112570201091111LL,
};

/* Expected fdiv (va[i]): va[i] / K (since Y / K == 0). */
static const long long vd[] =
{
  0LL,
  0LL,
  0LL,
  0LL,
  0LL,
  1LL,
  -1LL,
  1LL,
  -2LL,
};

static const long long fa[] =
{
  -5LL,
  4294967301LL,                 /* D + 5 */
  -4294967301LL,                /* -(D + 5) */
  4294967295LL,                 /* D - 1 */
  0LL,
  -5LL,
  4294967296LL,                 /* D */
  -9223372036854775807LL - 1LL, /* LLONG_MIN */
  5LL,
};

static const long long fb[] =
{
  0LL,
  4294967296LL,                 /* D */
  0LL,
  4294967296LL,                 /* D */
  -4294967296LL,                /* -D */
  4294967301LL,                 /* D + 5 */
  4294967296LL,                 /* D */
  -9223372036854775807LL - 1LL, /* LLONG_MIN */
  -5LL,
};

/* Expected fbias (fa[i], fb[i]): fa[i] / D - fb[i] / D. */
static const long long fe[] =
{
  0LL,
  0LL,
  -1LL,
  -1LL,
  1LL,
  -1LL,
  0LL,
  0LL,
  0LL,
};

#endif /* !pic14 && !pdk13 && !pdk14 && !pdk15 */

void
testBug4332 (void)
{
#ifndef __SDCC_ds390 // Bug #4379
#if !defined(__SDCC_pic14) && !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15)
  unsigned char i;

  for (i = 0; i < sizeof va / sizeof va[0]; i++)
    {
      ASSERT (fmod (va[i]) == ve[i]);
      ASSERT (fdiv (va[i]) == vd[i]);
    }

  for (i = 0; i < sizeof fa / sizeof fa[0]; i++)
    {
      ASSERT (fbias (fa[i], fb[i]) == fe[i]);
    }
#endif
#endif

#if !defined(__SDCC_pic14)
  /* The ticket's shape: constant propagation turns y into a literal
     and CSE re-folds "y % K" via operandOperation.  The whole
     expression folds, so no runtime 64-bit code is needed and this
     also runs on the low-memory pdk targets. */
  {
    long long y = Y;

    ASSERT ((y % K) == Y);
    ASSERT ((y / K) == 0);
  }
#endif

#if !defined(__SDCC_pic14)
  /* GETABIT, GETBYTE and GETWORD folded at the 32-bit width, so a
     64-bit operand was truncated before the bits were extracted
     (the FIXME in operandOperation). */
  {
    long long x = 4294967296LL;               /* 2^32 */

    ASSERT (((x >> 32) & 0xFF) == 0x01);      /* GETBYTE */
    ASSERT (((x >> 32) & 0xFFFF) == 0x0001);  /* GETWORD */
  }
  {
    long long x = 549755813888LL;             /* 2^39 */

    ASSERT (((x >> 39) & 1) == 1);            /* GETABIT */
  }
  {
    long long x = Y;

    ASSERT (((x >> 32) & 0xFF) == 0x93);      /* GETBYTE, negative */
  }
#endif

  /* Folded by the front end: covers the ticket's expressions on
     targets without a long long type (pic14). */
  ASSERT ((Y % K) == Y);
  ASSERT ((Y / K) == 0);
}
