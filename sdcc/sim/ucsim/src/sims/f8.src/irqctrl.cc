/*
 * Simulator of microcontrollers (irqctrl.cc)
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

#include "irqctrlcl.h"


cl_irqctrl::cl_irqctrl(class cl_uc *auc, t_addr the_addr, const char *aname):
  cl_hw(auc, HW_INTERRUPT, 0, aname)
{
  addr= the_addr;
  set_name(aname);
}

int
cl_irqctrl::init(void)
{
  cl_hw::init();
  
  enablel = register_cell(uc->rom, addr+0);
  enableh = register_cell(uc->rom, addr+1);
  activel = register_cell(uc->rom, addr+2);
  activeh = register_cell(uc->rom, addr+3);
  return 0;
}


void
cl_irqctrl::reset(void)
{
  enablel->W(0);
  enableh->W(0);
  activel->W(0);
  activeh->W(0);
}


t_mem
cl_irqctrl::read(class cl_memory_cell *cell)
{
  conf(cell, NULL);
  return cell->get();
}

void
cl_irqctrl::write(class cl_memory_cell *cell, t_mem *val)
{
  if (conf(cell, val))
    return;
  
  cell->set(*val);
}

void
cl_irqctrl::print_info(class cl_console_base *con)
{
  con->dd_printf("Simulation of %s[%d] is turned %s\n", get_name(), id,
		 on?"ON":"OFF");
  con->dd_printf("Addr= 0x%04x\n", AU(addr));
  con->dd_printf(" ENABLE= ");
  con->print_bin(enablel->read(), 8);
  con->print_bin(enableh->read(), 8);
  con->dd_printf(" ACTIVE= ");
  con->print_bin(activel->read(), 8);
  con->print_bin(activeh->read(), 8);
  con->dd_printf("\n");
}


/* End of f8.src/irqctrl.cc */
