/* Bug #4175: a member of a constexpr object must not have a
   volatile- or restrict-qualified type. */

#ifdef __SDCC
#pragma std_c23
#endif

typedef int nonempty_translation_unit;

#ifdef __SDCC
#ifdef TEST1
/* A volatile member is invalid even when its initialiser is constant. */
struct S { volatile int member; };
constexpr struct S object = {1}; /* DIAG(SDCC, 344) */
#endif

#ifdef TEST2
/* A nested aggregate member is subject to the same restriction. */
struct Inner { volatile int member; };
struct Outer { struct Inner nested; };
constexpr struct Outer object = {{1}}; /* DIAG(SDCC, 344) */
#endif

#ifdef TEST3
/* The member is invalid because restrict qualifies its pointer type. */
struct S { int *restrict member; };
constexpr struct S object = {0}; /* DIAG(SDCC, 344) */
#endif

#ifdef TEST4
/* Check the members of a structure that is an array element. */
struct Inner { volatile int member; };
struct Outer { struct Inner nested[1]; };
constexpr struct Outer object = {{{1}}}; /* DIAG(SDCC, 344) */
#endif

#ifdef TEST5
/* The restriction also applies to a union member not selected by the initialiser. */
union U { int member; volatile int other; };
constexpr union U object = {.member = 1}; /* DIAG(SDCC, 344) */
#endif

#ifdef TEST6
/* An unqualified int member is permitted. */
struct S { int member; };
constexpr struct S object = {1};
#endif

#ifdef TEST7
/* A null initialiser is valid for an unqualified pointer member. */
struct S { int *member; };
constexpr struct S object = {0};
#endif

#ifdef TEST8
/* Volatile qualification of the referenced type does not qualify the pointer. */
struct Pointee { volatile int member; };
struct S { volatile struct Pointee *member; };
constexpr struct S object = {0};
#endif

#ifdef TEST9
/* An ordinary compound literal may contain a volatile member even if
   the compiler can evaluate its initialiser at translation time. */
struct S { volatile int member; };
struct S *object = &(struct S){1};
#endif
#endif
