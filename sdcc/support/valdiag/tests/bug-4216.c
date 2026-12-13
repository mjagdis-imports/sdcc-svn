/* Bug #4216: a compound literal must not have a variable length array type. */

typedef int nonempty_translation_unit;

#ifdef TEST1C99
/* C99 forbids a runtime bound even when the literal's value is discarded. */
void f(int n)
{
  (int[n]){0}; /* ERROR */ /* DIAG(SDCC, 382) */
}
#endif

#ifdef TEST2C99
/* A fixed outer bound does not make the size of a VLA element constant. */
void f(int n)
{
  (int[2][n]){{0}}; /* ERROR */ /* DIAG(SDCC, 382) */
}
#endif

#ifdef TEST3C99
/* A typedef does not hide the variable bound of the array element. */
void f(int n)
{
  typedef int V[n];
  (V[2]){{0}}; /* ERROR */ /* DIAG(SDCC, 382) */
}
#endif

#ifdef TEST4C99
/* A constant expression supplies a fixed bound. */
int f(void)
{
  return (int[1 + 1]){1, 2}[1];
}
#endif

#ifdef TEST5C99
/* An omitted bound is permitted when the initialiser determines it. */
int f(void)
{
  return (int[]){1, 2}[1];
}
#endif

#ifdef TEST6C99
/* A pointer to a VLA is variably modified but is not itself a VLA. */
void f(int n)
{
  int (*p)[n] = (int (*)[n]){0};
  (void)p;
}
#endif

#ifdef TEST7C99
/* An array of pointers has a known size even if the pointers refer to VLAs. */
void f(int n)
{
  (int (*[2])[n]){0};
}
#endif

/* Empty initialisers and storage classes in compound literals need C23. */
#ifdef __SDCC
#pragma std_c23

#ifdef TEST8
/* An empty initialiser does not make a VLA compound literal valid. */
void f(int n)
{
  (int[n]){}; /* ERROR(SDCC) */ /* DIAG(SDCC, 382) */
}
#endif

#ifdef TEST9
/* The rule also applies to compound literals with a storage-class specifier. */
void f(int n)
{
  (register int[n]){}; /* ERROR(SDCC) */ /* DIAG(SDCC, 382) */
}
#endif

#ifdef TEST10
/* A valid explicit storage class still permits a fixed-bound array. */
int f(void)
{
  return (static int[2]){1, 2}[1];
}
#endif

#endif
