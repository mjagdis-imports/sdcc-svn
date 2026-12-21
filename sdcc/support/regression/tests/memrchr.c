/* memrchr.r - test memrchr */

#include <testfwk.h>

#include <string.h>
#include <limits.h>

char buf[16];

void testMrchr(void)
{
#ifdef __SDCC
	ASSERT(memrchr(buf, 0, 16) == buf + 15);
	buf[4] = 'A';
	ASSERT(memrchr(buf, 'A', 16) == buf + 4);
	ASSERT(memrchr(buf, 'B', 16) == NULL);
	ASSERT(memrchr(buf, 'A' + (1ull + UCHAR_MAX), 16) == buf + 4);
	buf[0] = 'C';
	ASSERT(memrchr(buf, 'C', 16) == buf);
#endif
}

