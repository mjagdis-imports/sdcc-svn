/*
   sieve.c

   This variant of the sieve of Eratosthenes was, following its 1981 publication in Byte Magazine,
   a popular benchmark for array acces throughout the 1980s and 1990s.
*/

#include <testfwk.h>

#if defined (__SDCC_sm83) || defined (__SDCC_stm8) || defined (__SDCC_f8) || defined (__SDCC_f8l)
//#define SIZE 2048
//#define EXPECTED 563
#define SIZE 4096
#define EXPECTED 1027
#else
#define SIZE 8192
#define EXPECTED 1899
#endif

#if defined (__SDCC_mcs51) || defined(__SDCC_ds390)
__xdata char flags[SIZE];
#else
char flags[SIZE];
#endif



void testSieve (void) {
    int i, prime, k, count; 
//    for (iter = 1; iter <= 10; iter ++) {
        count=0 ; 
        for (i = 0; i < SIZE; i++)
            flags[i]=1; 

        for (i = 0; i < SIZE; i++) { 
            if (flags[i]) {
                prime = i + i + 3; 
                k = i + prime; 
                while (k < SIZE) { 
                    flags[k]=0; 
                    k += prime; 
                }
                count = count + 1;
            }
        }
//    }
    ASSERT (count == EXPECTED);
}

