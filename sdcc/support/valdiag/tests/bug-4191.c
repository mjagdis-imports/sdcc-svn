/* Integer values must be exactly representable in constexpr floating objects. */
#ifdef __SDCC
#pragma std_c23
#elif !defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

void unrelated (void);

#ifndef SKIP_C23
#ifdef TEST1
constexpr float object = 16777217L; /* ERROR(SDCC) */
#endif

#ifdef TEST2
constexpr float object = -16777217L; /* ERROR(SDCC) */
#endif

#ifdef TEST3
/* Do not round the integer through host double before checking it. */
constexpr float object = 9007199254740993ULL; /* ERROR(SDCC) */
#endif

#ifdef TEST4
constexpr float object = 18446744073709551615ULL; /* ERROR(SDCC) */
#endif

#ifdef TEST5
struct S { float x; };
constexpr struct S object = {16777217L}; /* ERROR(SDCC) */
#endif

#ifdef TEST6
constexpr float object[2] = {16777216L, 16777217L}; /* ERROR(SDCC) */
#endif

#ifdef TEST7
int test (void)
{
  constexpr float object = 16777217L; /* ERROR(SDCC) */
  return object != 0;
}
#endif

#ifdef TEST8
/* The signed minimum is an exact power of two; avoid signed negation overflow. */
constexpr float object = (-9223372036854775807LL - 1);
#endif

#ifdef TEST9
constexpr float object = 9223372036854775808ULL;
#endif

#ifdef TEST10
constexpr float object = 16777216L;
#endif

#ifdef TEST11
constexpr float object = 16777215L;
#endif

#ifdef TEST12
/* A floating literal already has its target floating type's value. */
constexpr float object = 0.1f;
#endif

#ifdef TEST13
/* An explicit conversion occurs before the constexpr initialisation. */
constexpr float object = (float)16777217L;
#endif

#ifdef TEST14
/* Ordinary floating initialisation may round the value. */
float object = 16777217L;
#endif

#ifdef TEST15
struct I { float x; };
struct S { struct I a[2]; };
constexpr struct S object = {{{16777216L}, {16777217L}}}; /* ERROR(SDCC) */
#endif
#ifdef TEST16
constexpr unsigned long long source = 9007199254740993ULL;
constexpr float object = source; /* ERROR(SDCC) */
#endif

#ifdef TEST17
/* Reading a constexpr must preserve its explicit conversion. */
constexpr int source = (int)1.5;
constexpr float object = source;
#endif

#ifdef TEST18
/* Signed maximum loses low bits in binary32. */
constexpr float object = 9223372036854775807LL; /* ERROR(SDCC) */
#endif

#ifdef TEST19
/* A large negative magnitude must be checked without signed overflow. */
constexpr float object = -9223372036854775807LL; /* ERROR(SDCC) */
#endif

#ifdef TEST20
/* The signed minimum remains exact through a named constant. */
constexpr long long source = (-9223372036854775807LL - 1);
constexpr float object = source;
#endif

#ifdef TEST21
/* A nearby unsigned value above the signed range is inexact. */
constexpr float object = 9223372036854775809ULL; /* ERROR(SDCC) */
#endif

#ifdef TEST22
/* A negative boundary power of two is exact. */
constexpr float object = -16777216L;
#endif

#ifdef TEST23
/* A small negative integer is exact. */
constexpr float object = -16777215L;
#endif

#ifdef TEST24
/* Zero remains exact. */
constexpr float object = 0;
#endif

#ifdef TEST25
/* Signed bit-precise inputs retain their low integer bits. */
constexpr float object = (_BitInt(64))9007199254740993LL; /* ERROR(SDCC) */
#endif

#ifdef TEST26
/* Unsigned bit-precise inputs retain their low integer bits. */
constexpr float object = (unsigned _BitInt(64))18446744073709551615ULL; /* ERROR(SDCC) */
#endif

#ifdef TEST27
/* A signed bit-precise minimum is an exact power of two. */
constexpr float object = (_BitInt(25))(-16777216L);
#endif

#ifdef TEST28
/* An exactly representable integer near the unsigned maximum remains valid. */
constexpr float object = 18446742974197923840ULL;
#endif
#endif
