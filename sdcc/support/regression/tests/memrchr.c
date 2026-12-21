/* memrchr.r - test memrchr */

#include <testfwk.h>

#include <string.h>

char buf[16];

void testMrchr(void)
{
#ifdef __SDCC
	ASSERT(memrchr(buf, 0, 16) == buf + 15);
	buf[4] = 'A';
	ASSERT(memrchr(buf, 'A', 16) == buf + 4);
	ASSERT(memrchr(buf, 'B', 16) == NULL);
#endif
}

