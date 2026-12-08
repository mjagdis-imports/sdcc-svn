/*-------------------------------------------------------------------------
   malloc.h - dynamic memory allocation header

   Copyright (C) 2004, Vangelis Rokas <vrokas AT otenet.gr>
   Copyright (C) 2019 Gonzalo Pérez de Olaguer Córdoba <salo@gpoc.es>

   This library is free software; you can redistribute it and/or modify it
   under the terms of the GNU General Public License as published by the
   Free Software Foundation; either version 2, or (at your option) any
   later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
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

#ifndef __MALLOC_H__
#define __MALLOC_H__

#include <stdlib.h>

/* when MALLOC_MAX_FIRST is 1, the memory allocator tries to find a block
 * that fits the requested size without merging (initially), if this block
 * is not found, then tries to merge adjacent blocks. If MALLOC_MAX_FIRST is
 * set 0, then the allocator tries to merge adjacent blocks in the first
 * place.  Both behaviours may give better results when used in certain
 * circumstancs. I.e. if realloc is to be used, leaving some space after the
 * block, will allow realloc to allocate it, otherwise it may result in much
 * more memory fragmentation. An algorithm can be implemented to allow small
 * fragments to be allocated but this is much too complicated for the PIC18F's
 * architecture */
#define MALLOC_MAX_FIRST	0

#define MAX_BLOCK_SIZE	0x7f		/* 127 bytes */
#define	MAX_HEAP_SIZE	0x200		/* 512 bytes */

#define ALLOC_FLAG		0x80
#define HEADER_SIZE		1

/*
 * Structure of memory block header:
 * bit 7 (MSB): allocated flag
 * bits 0-6: pointer to next block (max length: 126)
 *
 */
typedef union {
  unsigned char datum;
  struct {
    unsigned count: 7;    /* 0: last block, else block size including this header */
    unsigned alloc: 1;    /* 0: free, 1: allocated */
  } bits;
} _malloc_rec;

#define PTR2REC(p)    ((_malloc_rec _MALLOC_SPEC *)((unsigned int)(p) - 1))
#define REC2PTR(r)    ((void _MALLOC_SPEC *)((unsigned int)(r) + 1))
#define NEXTREC(r)    ((_malloc_rec _MALLOC_SPEC *)((unsigned int)(r) + (r)->bits.count))

extern _malloc_rec _MALLOC_SPEC *__sdcc_heap;

/* (re)allocate the specified block with the specified size */
void _MALLOC_SPEC *__sdcc_alloc (void _MALLOC_SPEC *ptr, size_t size);

#endif

