/* bug-1727.c
   PIC16: internal compiler error ("FATAL Compiler Internal Error in
   gen.c") was triggered by assigning an integer, cast to a
   "__data void *" pointer, to a struct member inside a for loop.
*/

#pragma disable_warning 88
#pragma disable_warning 127
#pragma disable_warning 322

#include <testfwk.h>

typedef struct {
    __data void *ptr;
} foo_t;

static foo_t foo;

void
testBug1727 (void)
{
    unsigned char i;

    /* the exact pattern that used to crash the code generator */
    for (i = 0; i < 4; ++i) {
        foo.ptr = (__data void *) i;
        ASSERT ((unsigned int) foo.ptr == (unsigned int) i);
    }

    /* a wider value must survive the int -> pointer conversion too,
       unless __data has only 256 addresses. */
#if !(defined(__SDCC_mcs51) || defined(__SDCC_ds390) || defined(__SDCC_pdk14) || defined(__SDCC_pdk15))
    foo.ptr = (__data void *) 0x1234;
    ASSERT ((unsigned int) foo.ptr == 0x1234);
#endif
}
