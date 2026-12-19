/* bug-4013.c
   __at gives the function pointer a fixed address. It should not make
   SDCC warn about a qualified function return type.
 */

#include <testfwk.h>

#if defined(__SDCC_pic16)
/* 0xff81 & 0xFFF = 0xF81 falls into the SFR area (0xF80-0xFFF) of
   PIC18 devices; use plain RAM instead */
#define FIXED_AT 0x01A0
#else
#define FIXED_AT 0xff81
#endif

__at(FIXED_AT) void (*f)(void);
void (*__at(FIXED_AT) g)(void);

typedef void (*ftype)(void);
ftype __at(FIXED_AT) h;

void
testBug (void)
{
}
