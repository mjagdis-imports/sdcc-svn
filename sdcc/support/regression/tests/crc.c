/* crc.c
   A CRC check. Mostly to test a z80 peephole optimiser rule for conditional jumps on the topmost bit.
 */

#include <testfwk.h>

char buf[16];

int k_crc(void) {
    unsigned char crc = 0;
    for (int i = 0; i < 16; i++) {
        crc ^= buf[i];
        for (unsigned char b = 0; b < 8; b++) {
            if (crc & 0x80)
                crc = (unsigned char)((crc << 1) ^ 0x07);
            else
                crc = (unsigned char)(crc << 1);
        }
    }
    return crc;
}

void testCrc(void)
{
    buf[7] = 23;
    ASSERT(k_crc() == 237);
}

