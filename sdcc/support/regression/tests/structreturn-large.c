/** Test struct return larger than 8 bytes.
 */

#include <testfwk.h>
#include <string.h>

// pdk and mcs51 small / medium / --stack-auto: lack of memory. mos6502 and
// pic14: struct return of size >8 not supported. pic16: wrong results.
#if !defined(SDCC_PDK) && !defined(SDCC_MOS) && !defined(__SDCC_pic14) && !defined(__SDCC_pic16) && \
  !(defined(__SDCC_mcs51) && (defined(__SDCC_MODEL_SMALL) || defined(__SDCC_MODEL_MEDIUM) || defined(__SDCC_STACK_AUTO)))
#define TEST_LARGE_STRUCT_RETURN
#endif

#ifdef TEST_LARGE_STRUCT_RETURN

struct s9
{
  unsigned char c[9];
};

struct s10
{
  unsigned char a;
  unsigned long b;
  unsigned long c;
  unsigned char d;
};

struct s40
{
  unsigned char c[40];
};

struct s300
{
  unsigned char c[300];
};

struct s9 g9;
__data struct s10 z10;
const struct s40 k40 = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
  21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40}};

struct s9
ret9 (unsigned char x)
{
  struct s9 r;
  for (unsigned char i = 0; i < 9; i++)
    r.c[i] = x + i;
  return r;
}

struct s9
ret9g (void)
{
  return g9;
}

struct s10
ret10z (void)
{
  return z10;
}

struct s40
ret40k (void)
{
  return k40;
}

#if !defined(__SDCC_f8) && !defined(__SDCC_f8l) // f8: no return values of 256 bytes or more
struct s300 g300;

struct s300
ret300 (unsigned char x)
{
  struct s300 r;
  for (unsigned int i = 0; i < 300; i++)
    r.c[i] = x + i;
  return r;
}

struct s300
ret300g (void)
{
  return g300;
}
#endif

#if defined(__SDCC_hc08) || defined(__SDCC_s08) // return f (); does not work on other ports yet
/* Return the result of a call. */
struct s9
ret9i (int i)
{
  return ret9 (i + 1);
}
#endif

/* 16-bit register parameter, still in a register when the caller */
/* pushes the hidden pointer. */
struct s9
ret9intparm (int x, struct s9 p)
{
  p.c[0] = x >> 8;
  p.c[1] = x;
  return p;
}

struct s9 r9tmp;

void
call9intparm (int a, int b)
{
  r9tmp = ret9intparm (a + b, g9);
}

#endif

void
testStructReturn (void)
{
#ifdef TEST_LARGE_STRUCT_RETURN
  struct s9 r9;
  struct s10 r10;
  struct s40 r40;

  r9 = ret9 (0x10);
  ASSERT (r9.c[0] == 0x10);
  ASSERT (r9.c[8] == 0x18);

  for (unsigned char i = 0; i < 9; i++)
    g9.c[i] = 0xa0 + i;
  r9 = ret9g ();
  ASSERT (r9.c[0] == 0xa0);
  ASSERT (r9.c[4] == 0xa4);
  ASSERT (r9.c[8] == 0xa8);

  z10.a = 0x01;
  z10.b = 0x02030405ul;
  z10.c = 0x06070809ul;
  z10.d = 0x0a;
  r10 = ret10z ();
  ASSERT (r10.a == 0x01);
  ASSERT (r10.b == 0x02030405ul);
  ASSERT (r10.c == 0x06070809ul);
  ASSERT (r10.d == 0x0a);

  r40 = ret40k ();
  ASSERT (!memcmp (&r40, &k40, sizeof (r40)));

#if !defined(__SDCC_f8) && !defined(__SDCC_f8l) // f8: no return values of 256 bytes or more
  {
    static struct s300 r300;
    r300 = ret300 (7);
    for (unsigned int i = 0; i < 300; i++)
      ASSERT (r300.c[i] == (unsigned char)(7 + i));
    for (unsigned int i = 0; i < 300; i++)
      g300.c[i] = i ^ 0x55;
    r300 = ret300g ();
    ASSERT (!memcmp (&r300, &g300, sizeof (r300)));
  }
#endif

#if defined(__SDCC_hc08) || defined(__SDCC_s08) // return f (); does not work on other ports yet
  r9 = ret9i (0x2f);
  ASSERT (r9.c[0] == 0x30);
  ASSERT (r9.c[8] == 0x38);
#endif

  call9intparm (0x5600, 0x78);
  ASSERT (r9tmp.c[0] == 0x56);
  ASSERT (r9tmp.c[1] == 0x78);
  ASSERT (r9tmp.c[8] == 0xa8);
#endif
}
