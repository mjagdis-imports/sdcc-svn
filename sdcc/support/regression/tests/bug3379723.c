/*
   bug3379723.c
*/

#include <testfwk.h>

#define UCHAR	unsigned char

#if defined(__SDCC_pdk13) || defined(__SDCC_pdk14) || defined(__SDCC_pdk15) || defined(__SDCC_pdk16)
__sfr __at 0x10 rGPIO_B_Output_Enable;
__sfr __at 0x11 rGPIO_B_Input_Enable;
__sfr __at 0x12 rGPIO_B;
#elif defined(__SDCC_sm83)
__sfr __at 0xfff0 rGPIO_B_Output_Enable;
__sfr __at 0xfff1 rGPIO_B_Input_Enable;
__sfr __at 0xfff2 rGPIO_B;
#else
__sfr __at 0xf0 rGPIO_B_Output_Enable;
__sfr __at 0xf1 rGPIO_B_Input_Enable;
__sfr __at 0xf2 rGPIO_B;
#endif

UCHAR _Check_B_By_B(UCHAR iAndMask)		// pull low
{
	UCHAR iVal, iOrMask;

	iOrMask = ~iAndMask;
	rGPIO_B_Input_Enable &= iAndMask;
	rGPIO_B_Output_Enable |= iOrMask;
	rGPIO_B |= iOrMask;
	iVal = rGPIO_B;
	iVal &= iAndMask;
	rGPIO_B &= iAndMask;
	rGPIO_B_Output_Enable &= iAndMask;
	rGPIO_B_Input_Enable |= iOrMask;

	return iVal;
}

void
testBug (void)
{
  ASSERT (1);
}

