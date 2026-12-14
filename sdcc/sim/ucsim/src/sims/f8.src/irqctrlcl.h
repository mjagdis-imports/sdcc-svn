/*
 * Simulator of microcontrollers (irqctrlcl.h)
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

#ifndef F8_IRQCTRLCL_HEADER
#define F8_IRQCTRLCL_HEADER

#include "hwcl.h"


class cl_irqctrl: public cl_hw
{
public:
  t_addr addr;
  MCELL *enablel, *enableh, *activel, *activeh;
public:
  cl_irqctrl(class cl_uc *auc, t_addr the_addr, const char *aname);
  virtual int init(void);
  virtual void reset(void);
  virtual t_mem read(class cl_memory_cell *cell);
  virtual void write(class cl_memory_cell *cell, t_mem *val);
  
  virtual void print_info(class cl_console_base *con);
};


#endif


/* End of f8.src/irqctrlcl.h */
