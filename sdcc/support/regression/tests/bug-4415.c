/* bug-4415.c
   An innue in thehandling of function parameters of redeclared inline functions.
*/

#include <testfwk.h>

inline int increment0(int x)
{
    return x + 1;
}
int increment0(int x);

inline int increment1(int x)
{
    return x + 1;
}
extern int increment1(int);

int f0(int value)
{
    return increment0(value);
}

int f1(int value)
{
    return increment1(value);
}

void testBug(void)
{
    ASSERT(f0(1) == 2);
    ASSERT(f1(1) == 2);
}

extern int increment0(int x);

