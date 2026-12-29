/*
   bug-4414.c

   And issue about the type of a struct/union assignment.
*/

#include <testfwk.h>

struct S {
    unsigned char x;
    unsigned int y;
};

volatile struct S a;
struct S b;

unsigned char f(void)
{
    return (a = b).x;
}

struct S array[2];
volatile unsigned char index;
volatile unsigned char result0;

void testBug(void)
{
    b.x = 1;
    b.y = 2;
    ASSERT(f() == 1);
    ASSERT(a.x == 1);
    ASSERT(a.y == 2);
    result0 = (array[index++] = b).x;
    ASSERT(index == 1);
    ASSERT(result0 == 1);
}

