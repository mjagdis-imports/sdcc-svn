/*
   bug-3165.c
   a crash in z80 code generation on __sfr right subtraction operand.
 */

#include <testfwk.h>

unsigned char effect_y_line;
#if defined(__SDCC_sm83)
volatile __sfr __at(0xff02) reg_SCY;
volatile __sfr __at(0xff04) reg_LY;
#elif defined(__SDCC_pic14) || defined(__SDCC_pic16)
volatile __sfr __at(0x182) reg_SCY;
volatile __sfr __at(0x184) reg_LY;
#elif defined(__SDCC_mcs51) || defined(__SDCC_ds390)
volatile __sfr __at(0x82) reg_SCY;
volatile __sfr __at(0x84) reg_LY;
#else
volatile __sfr __at(0x02) reg_SCY;
volatile __sfr __at(0x04) reg_LY;
#endif

void f(void) {
    effect_y_line = 10;
    reg_SCY = effect_y_line - reg_LY;
}

void
testBug(void)
{
}

