/* bug-3563.c
   A register save/restore issue in z80 built-in strncpy.
 */

#include <testfwk.h>

/*
 * zcc +zxn -clib=sdcc_iy -S repro.c -o repro.asm
 *
 * In repro.asm, _open saves DE and BC around the inline strncpy with
 * push de / push bc and restores them with pop de / pop bc. w and prev swap:
 * open() passes w to see() and returns prev.
 */

#include <string.h>

struct win { char pad[6]; char title[8]; };

struct win *top(void);
struct win *next(void);
void see(struct win *w);

struct win *open(const char *t)
{
    struct win *prev = top();
    struct win *w = next();

    strncpy(w->title, t, sizeof(w->title));
    see(prev);
    return w;
}

struct win s1, s2;

struct win *top(void)
{
    return &s1;
}

struct win *next(void)
{
    return &s2;
}

void see(struct win *w)
{
    ASSERT(w == &s1);
}

void testBug(void)
{
    ASSERT(open("test") == &s2);
    ASSERT(!strcmp(s2.title, "test"));
}

