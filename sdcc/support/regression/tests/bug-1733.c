/*
   bug-1733.c

   PIC16: dereferencing a pointer stored in a struct member to
   reach the first member of the pointed-to struct silently
   dropped the dereference
*/

#include <testfwk.h>

#if defined(__SDCC_pic16)
#define DSPEC __data
#else
#define DSPEC
#endif

typedef struct
{
  unsigned char field;
  unsigned char other;
} element_t;

typedef struct
{
  DSPEC element_t *head;
} queue_t;

static queue_t ready_queue;
static element_t elem;

static unsigned char
read_field (void)
{
  return ready_queue.head->field;
}

static unsigned char
read_other (void)
{
  return ready_queue.head->other;
}

void
testBug (void)
{
  ready_queue.head = &elem;
  elem.field = 0x5a;
  elem.other = 0xa5;

  ASSERT (read_field () == 0x5a);
  ASSERT (read_other () == 0xa5);

  ready_queue.head->field = 0x11;
  ASSERT (elem.field == 0x11);
  ready_queue.head->other = 0x22;
  ASSERT (elem.other == 0x22);
}

