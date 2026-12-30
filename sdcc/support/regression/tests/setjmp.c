/** setjmp/longjmp tests (focusing on getting the jump right).
*/
#include <testfwk.h>
#include <stdint.h>
#include <stdlib.h>

#if !defined(__SDCC_pic14) // Unimplemented setjmp
#include <setjmp.h>

unsigned int global_int = 0;
unsigned int *gpInt;

#if defined(__SDCC_mcs51)
#include <8052.h>

void
T2_isr (void) __interrupt (5) //no using
{
  //do not clear flag TF2 so it keeps interrupting !
  (*gpInt)++;
}
#endif

void
try_fun (jmp_buf catch, int except)
{
  longjmp (catch, except);
}

jmp_buf buf;

void g(void)
{
  longjmp(buf, 0); // When called with an argument of 0, longjmp() makes setjmp() return 1 instead.
  g();
}

void f1(void)
{
  static int i;
  int j;
  i= 0;
  j= setjmp(buf);
  ASSERT(i == j);
  i++;
  if (!j)
    g();
}

#endif

// Get FreeBSD version to skip part of test for known broken setjmp (FreeBSD bug #255320, affecting at least FreeBSD 13.0 and FreeBSD 13.1).
#ifdef __FreeBSD__
#include <sys/param.h>
#endif

void
testJmp (void)
{
#if !defined(__SDCC_pic14) // Unimplemented setjmp
  jmp_buf catch;
  int exception;

#if defined(__SDCC_mcs51)
  gpInt = &global_int;
  //enable the interrupt and set it's flag to generate some heavy stack usage
  ET2 = 1;
  EA = 1;
  TF2 = 1;
#endif

  exception = setjmp (catch);
  if (exception == 0)
    {
      try_fun (catch, 1);
      //should not get here!
      ASSERT (0);
    }
  ASSERT (exception == 1);

#if !defined(__FreeBSD__) || __FreeBSD_version >= 1302000 // Known FreeBSD 13.0 and 13.1 bug #255320.
  f1();
#endif
#endif

// C99 might require setjmp to be a macro. The standard seems self-contradicting on this issue.
//#ifndef setjmp
//  ASSERT(0);
//#endif
}

void testFptr (void)
{
#if !defined(__SDCC_pic14) // Unimplemented setjmp
// When setjmp is a macro is it then not allowed to take its address?
//  int (*setjmp_fptr) (jmp_buf) = &setjmp;
//  int ret = setjmp_fptr(buf);
  int ret = setjmp(buf);
  if (!ret)
    {
// mcs51/ds390/hc08/pdk/mos require longjmp to be reentrant when used in a function pointer
#if defined(__SDCC_STACK_AUTO) || \
    (!defined(__SDCC_mcs51) && !defined(__SDCC_ds390) && !defined(__SDCC_hc08) && !defined(__SDCC_s08) && \
     !defined(__SDCC_pdk14) && !defined(__SDCC_pdk15) && \
     !defined(__SDCC_huc6280) && !defined(__SDCC_mos6502) && !defined(__SDCC_mos65c02))
      _Noreturn
      void (*longjmp_fptr) (jmp_buf, int) = longjmp;

      longjmp_fptr(buf, 12345);
#endif
    }
  else
    {
      ASSERT (ret == 12345);
    }
#endif
}

// Patch #468. NB: STACK_PTR_SIZE should be defined in setjmp.c before #include <setjmp.h>
#ifndef TARGET_VERY_LOW_MEMORY
// Generate some predictable random data.  The data are printed for debugging.
void genRand(unsigned seed, volatile int *data, uint8_t len)
{
  srand(seed);
  __prints("seed ");
  __printu(seed);
  __prints(":");
  for(uint8_t i=0; i<len; ++i)
  {
    data[i] = rand();
    __prints(" ");
    __printu(data[i]);
  }
  __prints("\n");
}

// Check the predictable random data; should be unchanged.
// The actual data are printed in case the checks fail.
void checkRand(unsigned seed, volatile int *data, uint8_t len)
{
  srand(seed);
  __prints("chck ");
  __printu(seed);
  __prints(":");
  for(uint8_t i=0; i<len; ++i)
  {
    __prints(" ");
    __printu(data[i]);
  }
  __prints("\n");
  for(uint8_t i=0; i<len; ++i)
  {
    int r = rand();
    ASSERT(data[i] == r);
  }
}
#endif

// Ensure locals are preserved across setjmp/longjmp. When longjmp returns
// control to the call site of setjmp, all accessible objects must retain
// the value they had when longjmp was called.
void
testLocals (void)
{
#if !defined(__SDCC_f8l) // Invalid instruction on f8l
#if !(defined(__SDCC_mcs51) && defined(__SDCC_STACK_AUTO)) // Fails, see patch #468
#if !defined(__SDCC_stm8) // Fails for a similar reason?
#if !defined(TARGET_VERY_LOW_MEMORY)
  // jmp_buf can be local
  jmp_buf buf;
  // 16 more bytes of local data
  volatile int data[8];

  // generate initial data
  genRand(1000, data, 8);
  switch ((uint8_t)setjmp(buf))
  {
  case 0:
    checkRand(1000, data, 8);
    // generate different data
    genRand(2000, data, 8);
    longjmp(buf, 1);
  case 1:
    checkRand(2000, data, 8);
    // generate different data
    genRand(3000, data, 8);
    longjmp(buf, 2);
  case 2:
    // longjmp preserved data
    checkRand(3000, data, 8);
  }
#endif
#endif
#endif
#endif
}
