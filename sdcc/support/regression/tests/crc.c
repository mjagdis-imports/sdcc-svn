/* crc.c
   A CRC check. Mostly to test a z80 peephole optimiser rule for conditional jumps on the topmost bit.
 */

#include <testfwk.h>

#define LEN 16

unsigned char buf[LEN];

int k_crc(void) {
    unsigned char crc = 0;
    for (int i = 0; i < LEN; i++) {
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

#include <stdint.h>

static uint8_t crc8(const uint8_t *p, uint16_t len)
{
	uint8_t crc = 0;
	uint8_t i;

	while (len--) {
		crc ^= *p++;
		for (i = 0; i < 8; i++) {
			if (crc & 0x80)
				crc = (uint8_t)(crc << 1) ^ 0x1D;
			else
				crc <<= 1;
		}
	}
	return crc;
}

static uint16_t crc16(const uint8_t *p, uint16_t len)
{
	uint16_t crc = 0;
	uint8_t i;

	while (len--) {
		crc ^= (uint16_t)*p++ << 8;
		for (i = 0; i < 8; i++) {
			if (crc & 0x8000)
				crc = (uint16_t)(crc << 1) ^ 0x1021;
			else
				crc <<= 1;
		}
	}
	return crc;
}

static uint32_t crc32(const uint8_t *p, uint16_t len)
{
	uint32_t crc = 0xFFFFFFFFul;
	uint8_t i;

	while (len--) {
		crc ^= (uint32_t)*p++ << 24;
		for (i = 0; i < 8; i++) {
			if (crc & 0x80000000ul)
				crc = (crc << 1) ^ 0x04C11DB7ul;
			else
				crc <<= 1;
		}
	}
	return crc ^ 0xFFFFFFFFul;
}

void testCrc(void)
{
    buf[7] = 23;
    ASSERT(k_crc() == 237);
    ASSERT(crc8(buf, LEN / 1) == 56);
    ASSERT(crc16(buf, LEN /2) == 25302u);
    ASSERT(crc32(buf, LEN / 4) == 955982468ul);
}

