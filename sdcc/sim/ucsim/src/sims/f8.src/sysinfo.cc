/*
 * Simulator of microcontrollers (sysinfo.cc)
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

#include "sysinfocl.h"


cl_sysinfo::cl_sysinfo(class cl_uc *auc, t_addr the_addr, const char *aname, bool is_f8l):
  cl_hw(auc, HW_DUMMY, 0, aname)
{
  l = is_f8l ? 0x01: 0x03;
  set_name(aname);
}

int
cl_sysinfo::init(void)
{
  cl_hw::init();
  
  sysinfol = register_cell(uc->rom, 0);
  sysinfol->W(l);
  sysinfoh = register_cell(uc->rom, 1);
  sysinfoh->W(0x01);

  return 0;
}

t_mem
cl_sysinfo::read(class cl_memory_cell *cell)
{
  conf(cell, NULL);
  return cell->get();
}

void
cl_sysinfo::print_info(class cl_console_base *con)
{
  con->dd_printf("Simulation of %s[%d] is turned %s\n", get_name(), id,
		 on?"ON":"OFF");
  con->dd_printf(" SYSINFO= ");
  con->print_bin(sysinfol->read(), 8);
  con->print_bin(sysinfoh->read(), 8);
  con->dd_printf("\n");
}

/* End of f8.src/sysinfo.cc */
