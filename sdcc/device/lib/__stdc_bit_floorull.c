/*-------------------------------------------------------------------------
   __stdc_bit_floorull.c - part of bit and byte utilities

   This library is free software; you can redistribute it and/or modify it
   under the terms of the GNU General Public License as published by the
   Free Software Foundation; either version 2, or (at your option) any
   later version.
-------------------------------------------------------------------------*/

#include <stdbit.h>

unsigned long long
__stdc_bit_floorull(unsigned long long value)
{
    __stdc_bitcount_t width = __stdc_bit_width(value);

    if (width == 0)
        return 0;

    return 1ull << (width - 1);
}
