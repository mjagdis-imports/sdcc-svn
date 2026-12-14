/*
 * Simulator of microcontrollers (gpio.cc)
 *
 * Copyright (c) 2026 Philipp Klaus Krause
 *
 */

/* This file is part of microcontroller simulator: ucsim.

UCSIM is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

UCSIM is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with UCSIM; see the file COPYING.  If not, write to the Free
Software Foundation, 59 Temple Place - Suite 330, Boston, MA
02111-1307, USA. */
/*@1@*/

#include "gpiocl.h"


cl_gpio::cl_gpio(class cl_uc *auc, t_addr the_addr, const char *aname):
  cl_hw(auc, HW_GPIO, 0, aname)
{
  addr= the_addr;
  set_name(aname);
}

int
cl_gpio::init(void)
{
  cl_hw::init();
  
  ddr = register_cell(uc->rom, addr+0);
  odr = register_cell(uc->rom, addr+2);
  idr = register_cell(uc->rom, addr+4);
  pr  = register_cell(uc->rom, addr+6);
  return 0;
}

t_mem
cl_gpio::read(class cl_memory_cell *cell)
{
  conf(cell, NULL);
  return cell->get();
}

void
cl_gpio::write(class cl_memory_cell *cell, t_mem *val)
{
  if (conf(cell, val))
    return;
  
  cell->set(*val);
}

void
cl_gpio::print_info(class cl_console_base *con)
{
  con->dd_printf("Simulation of %s[%d] is turned %s\n", get_name(), id,
		 on?"ON":"OFF");
  con->dd_printf("Addr= 0x%04x\n", AU(addr));
  con->dd_printf(" DDR= ");
  con->print_bin(ddr->read(), 8);
  con->dd_printf(" ODR= ");
  con->print_bin(odr->read(), 8);
  con->dd_printf(" IDR= ");
  con->print_bin(idr->read(), 8);
  con->dd_printf(" PR= ");
  con->print_bin(pr->read(), 8);
  con->dd_printf("\n");
}

/* End of f8.src/gpio.cc */
