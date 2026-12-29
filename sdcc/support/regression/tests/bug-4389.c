/* bug-4389.c
   With --reserve-regs-iy on z80, a 1-byte global operand of an
   AND/OR/XOR against a multi-bit byte literal was loaded into A by
   fetching its address into HL (ld hl,sym), clobbering a live HL
   that the surrounding expression still needed.  The surrounding
   subtraction was then computed from the wrong operand.

   The three test functions below mirror the shape of the reporter's
   code.  Each exercises one of the three operators.  The expected
   values follow from pos->y = 0x4000, dy = 0x0100 and dy_diag =
   0x0200.

   The AND case must select dy because 0x01 & (0x04|0x08) is 0 and
   the OR and XOR cases must select dy_diag because 0x01|(0x04|0x08)
   and 0x01^(0x04|0x08) are both non-zero.
  */

#include <testfwk.h>

typedef unsigned char uint8_t;
typedef unsigned int uint16_t;

typedef union
{
    struct
    {
        uint8_t integer;
    } part;
    uint16_t value;
} ffp16_t;

struct position_data_s
{
    ffp16_t x;
    ffp16_t y;
};

struct hero_movement_data_s
{
    ffp16_t dx;
    ffp16_t dy;
    ffp16_t dx_diag;
    ffp16_t dy_diag;
};

ffp16_t new_pos;
struct position_data_s *pos;
struct hero_movement_data_s *move;
uint8_t controller;

struct position_data_s posdata;
struct hero_movement_data_s movedata;

static void setup4389 (void)
{
    posdata.x.value = 0x0000;
    posdata.y.value = 0x4000;
    movedata.dx.value = 0x0000;
    movedata.dy.value = 0x0100;
    movedata.dx_diag.value = 0x0000;
    movedata.dy_diag.value = 0x0200;
    pos = &posdata;
    move = &movedata;
    new_pos.value = 0x0000;
    controller = 0x01;
}

void f_and_4389 (void)
{
    if (controller & 0x01)
    {
        new_pos.value = pos->y.value - ((controller & (0x04 | 0x08)) ? move->dy_diag.value : move->dy.value);
        pos->y.value = new_pos.value;
    }
}

void f_or_4389 (void)
{
    if (controller & 0x01)
    {
        new_pos.value = pos->y.value - ((controller | (0x04 | 0x08)) ? move->dy_diag.value : move->dy.value);
        pos->y.value = new_pos.value;
    }
}

void f_xor_4389 (void)
{
    if (controller & 0x01)
    {
        new_pos.value = pos->y.value - ((controller ^ (0x04 | 0x08)) ? move->dy_diag.value : move->dy.value);
        pos->y.value = new_pos.value;
    }
}

void testBug (void)
{
    setup4389 ();
    f_and_4389 ();
    ASSERT (new_pos.value == 0x3F00);
    ASSERT (pos->y.value == 0x3F00);
}

void testBugOr (void)
{
    setup4389 ();
    f_or_4389 ();
    ASSERT (new_pos.value == 0x3E00);
    ASSERT (pos->y.value == 0x3E00);
}

void testBugXor (void)
{
    setup4389 ();
    f_xor_4389 ();
    ASSERT (new_pos.value == 0x3E00);
    ASSERT (pos->y.value == 0x3E00);
}
