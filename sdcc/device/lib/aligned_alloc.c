/*-------------------------------------------------------------------------
   aligned_alloc.c

   Philipp Klaus Krause, philipp@informatik.uni-frankfurt.de 2013

   (c) 2015 Goethe-Universität Frankfurt

   This library is free software; you can redistribute it and/or modify it
   under the terms of the GNU General Public License as published by the
   Free Software Foundation; either version 2, or (at your option) any
   later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License 
   along with this library; see the file COPYING. If not, write to the
   Free Software Foundation, 51 Franklin Street, Fifth Floor, Boston,
   MA 02110-1301, USA.

   As a special exception, if you link this library with other files,
   some of which are compiled with SDCC, to produce an executable,
   this library does not by itself cause the resulting executable to
   be covered by the GNU General Public License. This exception does
   not however invalidate any other reasons why the executable file
   might be covered by the GNU General Public License.
-------------------------------------------------------------------------*/

#include <stddef.h>

/* it is important to declare this function extern before including
   the inline definition to give it external linkage */

#if defined(__SDCC_mcs51) || defined(__SDCC_ds390) || defined(__SDCC_ds400)
#define _MALLOC_SPEC	__xdata
#elif defined(__SDCC_pic14) || defined(__SDCC_pic16)
#define _MALLOC_SPEC	__data
#else
#define _MALLOC_SPEC
#endif

extern void _MALLOC_SPEC *aligned_alloc(size_t alignment, size_t size);

#undef _MALLOC_SPEC

#include <stdlib.h>

