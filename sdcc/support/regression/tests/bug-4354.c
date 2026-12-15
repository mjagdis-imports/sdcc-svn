/* Regression test for SDCC bug #4354:
   Z80: wrong struct argument passed by value when HL is live.

   genPointerPush() (IPUSH_VALUE_AT_ADDRESS) emits "ex de,hl" to move
   a struct pointer held in DE into HL while HL is live, saving the
   live HL value in DE.  The following genMove() used a stale aop
   register cache (still claiming the pointer is in DE) and copied DE
   back over the pointer, so the struct was pushed from the wrong
   address.

   Here the struct argument's address is allocated to DE while HL
   holds the live value "b".  p->b points at "marker", so the buggy
   code reads marker (0xCAFE) instead of p->f.x (0xBEEF).
*/

#include <testfwk.h>

#ifdef __SDCC
#pragma std_c99
#endif

typedef struct { int x; } F;
typedef struct { int a,b,c,d; F f; } R;

int apply (int b, F f, int a);
R *get (void *u);

R p_obj;
int marker;
int received_x;

int apply (int b, F f, int a)
{
  (void) b;
  (void) a;
  received_x = f.x;
  return 0;
}

R *get (void *u)
{
  (void) u;
  return &p_obj;
}

/* Keep this function in exactly this shape: it is what triggers the
   buggy codegen (struct argument's address in DE, HL live). */
int test (void *u)
{
  R *p = get (u);
  int a = p->a, b = p->b, v1 = 0;
  v1 = apply (b, p->f, a);
  return v1;
}

void
testBug4354 (void)
{
  marker = 0xCAFE;
  p_obj.a = 0x1111;
  p_obj.b = (int) &marker;  /* buggy code reads the struct from here */
  p_obj.c = 0x3333;
  p_obj.d = 0x4444;
  p_obj.f.x = 0xBEEF;
  received_x = 0;
  ASSERT (test ((void *) &marker) == 0);
  ASSERT (received_x == 0xBEEF);
}