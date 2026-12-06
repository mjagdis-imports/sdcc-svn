/** bug-3822.c: An issue in optimisations on casts in the AST.
 */

#include <testfwk.h>

unsigned char nv = 0;
unsigned char nh = 0x80;

void sink1(unsigned long long x);
void sink2(unsigned long long x);
void sink3(unsigned long long x);

void testBug(void)
{
  sink1((unsigned char)(nv - 1));
  sink2((unsigned char)(nh << 1));
  sink3((unsigned char)nv);
}

void sink1(unsigned long long x)
{
  ASSERT(x == 0xff);
}

void sink2(unsigned long long x)
{
  ASSERT(x == 0x00);
}

void sink3(unsigned long long x)
{
  ASSERT(x == 0x00);
}

