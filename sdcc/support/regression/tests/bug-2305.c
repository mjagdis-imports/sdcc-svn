/*
   bug-2305.c register packing optimized away the assignment even though code generation for left shift cannot deal with sfr result operand.
 */

#include <testfwk.h>

#if defined(__SDCC_pdk13) || defined(__SDCC_pdk14) || defined(__SDCC_pdk15) || defined(__SDCC_pdk16)
__sfr __at 0x14 fd_select;
#elif defined(__SDCC_sm83)
__sfr __at 0xFFF4 fd_select;
#else
__sfr __at 0xF4 fd_select;
#endif

static void foo(unsigned char x)
{
	fd_select = 1 << x;
}

static void bar(unsigned char x)
{
	unsigned char a = 1 << x;
	fd_select = a;
}

void testBug(void)
{
}

