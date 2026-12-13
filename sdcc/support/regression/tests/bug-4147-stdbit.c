#include <limits.h>
/* Regression coverage for SDCC bug #4147.
 * Check typed stdbit macros, bit positions, and _BitInt widths.
 * The existing PIC16 library build must provide the __stdc_* helpers
 * before this test can be linked and executed on PIC16.
 */
#pragma std_c23
#include <testfwk.h>

#if __STDC_VERSION__ >= 202311L || defined(__SDCC)
#include <stdbit.h>
#endif

void testTypedByteOperations(void)
{
#if __STDC_VERSION__ >= 202311L || defined(__SDCC)
    volatile unsigned char x = 0x80u;
    volatile unsigned char y = 0x7fu;
    volatile unsigned char z = 0xfeu;
    volatile unsigned char a = 0xf0u;
    unsigned char converted = (typeof(a))~a;

    ASSERT(stdc_leading_zeros_uc(x) == 0);
    ASSERT(stdc_leading_zeros_uc(y) == 1);
    ASSERT(stdc_leading_ones_uc(x) == 1);
    ASSERT(stdc_leading_ones_uc(y) == 0);
    ASSERT(stdc_first_leading_one_uc(x) == 1);
    ASSERT(stdc_first_leading_one_uc((unsigned char)1u) == 8);
    ASSERT(stdc_first_leading_one_uc((unsigned char)0u) == 0);
    ASSERT(stdc_first_leading_zero_uc(y) == 1);
    ASSERT(stdc_first_leading_zero_uc((unsigned char)0xffu) == 0);
    ASSERT(stdc_first_trailing_one_uc((unsigned char)0x08u) == 4);
    ASSERT(stdc_first_trailing_zero_uc(z) == 1);
    ASSERT(stdc_first_trailing_zero_uc((unsigned char)0xffu) == 0);
    ASSERT(stdc_trailing_ones_uc((unsigned char)0x07u) == 3);
    ASSERT(stdc_trailing_zeros_uc((unsigned char)0x08u) == 3);
    ASSERT(stdc_count_ones_uc(a) == 4);

    /* Verify integer promotion and explicit byte conversion. */
    ASSERT((unsigned char)~a == 0x0fu);
    ASSERT(stdc_count_ones_uc((unsigned char)~a) == 4);
    ASSERT(stdc_count_ones((unsigned char)~a) == 4);

    /* Compare typeof with and without a volatile-qualified operand. */
    ASSERT(converted == 0x0fu);
    ASSERT(stdc_count_ones(converted) == 4);
    ASSERT(stdc_count_ones((typeof(a))~a) == 4);
    ASSERT(stdc_count_ones((typeof((unsigned char)0))~a) == 4);

    ASSERT(stdc_count_zeros_uc(a) == 4);
    ASSERT(stdc_bit_width_uc(x) == 8);
    ASSERT(stdc_bit_width_uc((unsigned char)0u) == 0);
    ASSERT(stdc_has_single_bit_uc(x));
    ASSERT(!stdc_has_single_bit_uc(y));
#endif
}

void testTypedWiderOperations(void)
{
#if __STDC_VERSION__ >= 202311L || defined(__SDCC)
    volatile unsigned short us = 0x8000u;
    volatile unsigned int ui = 1u;
    volatile unsigned long ul = 0x80000000ul;
    volatile unsigned long long ull = 0x8000000000000000ull;

    ASSERT(stdc_first_leading_one_us(us) == 1);
    ASSERT(stdc_first_leading_zero_us((unsigned short)0x7fffu) == 1);
    ASSERT(stdc_first_trailing_one_ui(ui) == 1);
    ASSERT(stdc_first_trailing_zero_ui((unsigned int)~1u) == 1);
    ASSERT(stdc_count_ones_ul(ul) == 1);
    ASSERT(stdc_bit_width_ul(ul) == 32);
    ASSERT(stdc_first_leading_one_ull(ull) == 1);
    ASSERT(stdc_bit_width_ull(ull) == 64);
#endif
}

void testFloorAndCeiling(void)
{
#if __STDC_VERSION__ >= 202311L || defined(__SDCC)
    volatile unsigned char x = 255u;
    volatile unsigned long long all = 0xffffffffffffffffull;

    ASSERT(stdc_bit_floor_uc((unsigned char)0u) == 0);
    ASSERT(stdc_bit_floor_uc((unsigned char)1u) == 1);
    ASSERT(stdc_bit_floor_uc(x) == 128u);
    ASSERT(stdc_bit_ceil_uc((unsigned char)3u) == 4u);
    ASSERT(stdc_bit_floor_ull(0x8000000000000000ull) == 0x8000000000000000ull);
    ASSERT(stdc_bit_floor_ull(all) == 0x8000000000000000ull);
#endif
}

void testBitIntWidths(void)
{
#if defined(__SDCC_BITINT_MAXWIDTH) && __SDCC_BITINT_MAXWIDTH >= 64
    volatile unsigned _BitInt(8) b8 = 0x80u;
    volatile unsigned _BitInt(16) b16 = 0x8000u;
    volatile unsigned _BitInt(32) b32 = 0x80000000ul;
    volatile unsigned _BitInt(56) b56 = 1ull << 55;

    ASSERT(stdc_leading_zeros(b8) == 0);
    ASSERT(stdc_leading_zeros(b16) == 0);
    ASSERT(stdc_leading_zeros(b32) == 0);
    ASSERT(stdc_leading_zeros(b56) == 0);
    ASSERT(stdc_first_leading_one(b8) == 1);
    ASSERT(stdc_first_leading_one(b16) == 1);
    ASSERT(stdc_first_leading_one(b32) == 1);
    ASSERT(stdc_first_leading_one(b56) == 1);
#endif
}

