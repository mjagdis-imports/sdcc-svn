/*
   bug-2855.c

   Missing non-inline definition of aligned_alloc
*/

#include <testfwk.h>

#include <stdlib.h>

#ifndef _MALLOC_SPEC
#define _MALLOC_SPEC
#endif

#if __STDC_VERSION__ >= 201112L
#if !defined(__APPLE__)
#if defined(__SDCC_pic14) || defined(__SDCC_pic16)
_MALLOC_SPEC char heap[33];
#endif

void _MALLOC_SPEC *(*volatile f)(size_t, size_t) __reentrant = &aligned_alloc;
#endif
#endif

void testBug(void)
{
#if __STDC_VERSION__ >= 201112L
#if !defined(__APPLE__)

#if defined(__SDCC_pic14) || defined(__SDCC_pic16)
  __sdcc_heapinit(heap, sizeof heap);
#endif

        int *buffer = (*f)(_Alignof(int), sizeof(int) * 2);

	buffer[0] = 23;
	buffer[1] = 42;
	ASSERT (buffer[0] == 23);
	ASSERT (buffer[1] == 42);
	free (buffer);
#endif
#endif
}

