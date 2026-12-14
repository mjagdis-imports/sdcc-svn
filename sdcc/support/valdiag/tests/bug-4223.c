/* Representability of the range of an enumeration (bug #4223). */

#ifdef __SDCC

#include <limits.h>

#ifdef TEST1
#pragma std_c23
/* Neither signed nor unsigned long long can represent both bounds. */
enum E { A = LLONG_MIN, B = ULLONG_MAX }; /* ERROR */ /* DIAG(SDCC, 306) */
#endif

#ifdef TEST2
#pragma std_c23
/* Reversing the order of the same bounds still leaves no common type. */
enum E { A = ULLONG_MAX, B = LLONG_MIN }; /* ERROR */ /* DIAG(SDCC, 306) */
#endif

#ifdef TEST3
#pragma std_c23
/* Signed long long can represent both endpoints of its own range. */
enum E { A = LLONG_MIN, B = LLONG_MAX };
_Static_assert(_Generic((enum E)0, signed long long: 1, default: 0), "signed enum type");
#endif

#ifdef TEST4
#pragma std_c23
/* Zero and ULLONG_MAX fit in unsigned long long, not in a smaller type. */
enum E { A = 0, B = ULLONG_MAX };
_Static_assert(_Generic((enum E)0, unsigned long long: 1, default: 0), "unsigned enum type");
#endif

#ifdef TEST5
#pragma std_c23
/* A fixed unsigned long long can also represent ULLONG_MAX. */
enum E : unsigned long long { A = ULLONG_MAX };
#endif

#ifdef TEST6
#pragma std_c23
/* A fixed signed long long cannot represent ULLONG_MAX, even on its own. */
enum E : signed long long { A = ULLONG_MAX }; /* ERROR */ /* DIAG(SDCC, 306) */
#endif

#ifdef TEST7
#pragma std_c23
/* A fixed unsigned long long cannot represent a negative enumerator. */
enum E : unsigned long long { A = -1 }; /* ERROR */ /* DIAG(SDCC, 306) */
#endif

#ifdef TEST8
#pragma std_c11
/* Before C23, an enumerator beyond the range of int is diagnosed on its own. */
enum E { A = ULLONG_MAX }; /* WARNING */ /* DIAG(SDCC, 291) */
#endif

#ifdef TEST9
#pragma std_c23
/* An unsigned constant can share a signed underlying type with -1. */
enum E { A = -1, B = ULONG_MAX };
_Static_assert(_Generic((enum E)0, signed long long: 1, default: 0), "mixed enum type");
#endif

#ifdef TEST10
#pragma std_c11
/* An unrepresentable range is an error even before C23. */
enum E { A = -1, B = ULLONG_MAX }; /* ERROR */ /* DIAG(SDCC, 306) */
#endif

/* C2Y permits bit-precise types as fixed enum underlying types. */
#if __SDCC_BITINT_MAXWIDTH >= 64
#ifdef TEST11
#pragma std_c2y
/* A fixed signed 64-bit bit-precise type can represent the signed endpoints. */
enum E : signed _BitInt(64) { A = LLONG_MIN, B = LLONG_MAX };
#endif

#ifdef TEST12
#pragma std_c2y
/* A fixed unsigned 64-bit bit-precise type can represent the unsigned maximum. */
enum E : unsigned _BitInt(64) { A = ULLONG_MAX };
#endif
#endif

#endif
