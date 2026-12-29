/* bug-4279.c
   A runtime shift count was lost while initializing the shifted operand.
 */

#include <testfwk.h>

#include <stdint.h>

static uint16_t f(uint16_t a, uint16_t b)
{
    uint16_t y = b;
    if (((uint16_t)((uint32_t)46766u >> (y & 15u))) < 32768u)
        y = a;
    return y | b;
}

void
testBug (void)
{
    /* Exercise zero and non-zero counts, including the reported failing inputs. */
    static const struct
    {
        uint16_t a, b, expected;
    } vectors[] =
    {
        { 0x0000u, 0x0000u, 0x0000u },
        { 0xffffu, 0xffffu, 0xffffu },
        { 0x8000u, 0x0001u, 0x8001u },
        { 0x0001u, 0x8000u, 0x8000u },
        { 0xffffu, 0x0100u, 0x0100u },
        { 0x00ffu, 0x0000u, 0x0000u },
        { 0x007fu, 0x8000u, 0x8000u },
        { 0x0001u, 0x007fu, 0x007fu },
        { 0xfffeu, 0x007fu, 0xffffu },
        { 0x7fffu, 0x8000u, 0x8000u },
        { 0x00ffu, 0x0002u, 0x00ffu },
        { 0x2aa0u, 0xebc0u, 0xebc0u },
        { 0x6504u, 0x1f48u, 0x7f4cu },
        { 0xef2au, 0xf8eeu, 0xffeeu },
        { 0xd86du, 0x8c55u, 0xdc7du },
        { 0x142eu, 0xbcfcu, 0xbcfeu },
        { 0xd179u, 0x9590u, 0x9590u },
        { 0xd26bu, 0x498fu, 0xdbefu },
        { 0x02e0u, 0x4fe4u, 0x4fe4u },
        { 0xd426u, 0xe184u, 0xf5a6u },
        { 0x704eu, 0x1f42u, 0x7f4eu },
        { 0x7797u, 0x501au, 0x779fu },
        { 0xe870u, 0xcbb9u, 0xebf9u },
        { 0x6eeeu, 0x9097u, 0xfeffu },
        { 0x1d6au, 0xfe8au, 0xffeau },
        { 0x4f2eu, 0x5df9u, 0x5fffu },
        { 0x21dcu, 0x1498u, 0x35dcu }
    };

    for (unsigned int i = 0; i < sizeof vectors / sizeof *vectors; ++i)
        ASSERT(f(vectors[i].a, vectors[i].b) == vectors[i].expected);
}
