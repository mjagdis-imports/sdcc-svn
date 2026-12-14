/* Bug #4224: array elements must have complete object type. */

#ifdef TEST1
/* An array typedef is invalid even without an object definition. */
struct S;
typedef struct S A[2]; /* ERROR */ /* DIAG(SDCC, 379) */
#endif

#ifdef TEST2
/* Completing only the outer array size does not complete its element. */
typedef int A[2][]; /* ERROR */ /* DIAG(SDCC, 379) */
#endif

#ifdef TEST3
/* A pointer declarator does not excuse an invalid array derivation. */
struct S;
struct S (*p)[2]; /* ERROR */ /* DIAG(SDCC, 379) */
#endif

#ifdef TEST4
/* An array of void has no complete object element type. */
typedef void A[2]; /* ERROR */ /* DIAG(SDCC, 379) */
#endif

#ifdef TEST5
/* The constraint also applies to incomplete union elements. */
union U;
typedef union U A[2]; /* ERROR */ /* DIAG(SDCC, 379) */
#endif

#ifdef TEST6
/* Each dimension must have a complete element type. */
typedef int A[2][3][]; /* ERROR */ /* DIAG(SDCC, 379) */
#endif

#ifdef TEST7
/* An array of a previously completed struct is valid. */
struct S { int member; };
typedef struct S A[2];
#endif

#ifdef TEST8
/* A pointer to an incomplete struct is a complete element type. */
struct S;
typedef struct S *A[2];
#endif

#ifdef TEST9
/* The outermost array size may be unknown. */
typedef int A[][2];
#endif

#ifdef TEST10
/* A pointer to an array of complete elements is valid. */
int (*p)[2];
#endif

#ifdef TEST11
/* A plain pointer to an incomplete struct is valid. */
struct S;
struct S *p;
#endif

#ifdef TEST12
/* A one-dimensional array of unknown size is allowed as a typedef. */
typedef int A[];
#endif

#ifdef TEST13
/* An array of pointers to incomplete union elements is valid. */
union U;
typedef union U *A[2];
#endif

#ifdef TEST14
/* Arrays with complete elements can be nested. */
typedef int A[2][3];
#endif

#ifdef TEST15
/* A typedef does not make a function type a valid array element. */
typedef int F(void);
typedef F A[2]; /* ERROR */ /* DIAG(SDCC, 380) */
#endif

#ifdef TEST16
/* A pointer to a function is a complete object type. */
typedef int F(void);
typedef F *A[2];
#endif
