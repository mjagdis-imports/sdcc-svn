/* bug-4332.c
   The bias of the signed power-of-two division sequence in
   geniCodeDivision was computed as a host int, which overflowed for
   shift counts >= 32; hosts that mask the shift count (e.g. x86) then
   used a wrong bias, so divisions like "a / 4294967296LL" gave wrong
   results (bug #4332).
*/

#include <testfwk.h>

#define D  4294967296LL            /* 2^32 */

#if !defined(__SDCC_pic14) && !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15)
/* pic14 has no long long; pdk13/pdk14/pdk15 lack the memory for the
   runtime 64-bit division below (see bug-3601). */

/* Both operands at runtime: exercises the bias sequence of the signed
   power-of-two division with a shift count of 32. */
static long long
fbias (long long a, long long b)
{
  return (a / D) - (b / D);
}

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
#if !defined(__SDCC_pic14) && !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15)
  unsigned char i;

  for (i = 0; i < sizeof fa / sizeof fa[0]; i++)
    {
      ASSERT (fbias (fa[i], fb[i]) == fe[i]);
    }
#endif
}
