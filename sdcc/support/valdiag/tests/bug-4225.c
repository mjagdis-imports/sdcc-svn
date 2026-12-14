/* Bug #4225: variably modified types cannot be declared at file scope. */

#ifdef TEST1
/* A pointer to a VLA cannot be declared at file scope. */
int n;
int (*p)[n]; /* ERROR */ /* DIAG(SDCC, 289) */
#endif

#ifdef TEST2
/* Internal linkage does not make a file-scope pointer to a VLA valid. */
int n;
static int (*p)[n]; /* ERROR */ /* DIAG(SDCC, 289) */
#endif

#ifdef TEST3
/* A block-scope pointer with no linkage can point to a VLA. */
void f (int n)
{
  int (*p)[n] = 0;
  (void)p;
}
#endif

#ifdef TEST4
/* A block-scope static pointer has static storage duration but no linkage. */
void f (int n)
{
  static int (*p)[n];
  (void)p;
}
#endif

#ifdef TEST5
/* A parameter in a function prototype can be a pointer to a VLA. */
void f (int n, int (*p)[n]);
#endif

#ifdef TEST6
/* A constant outer bound does not make a VLA valid at file scope. */
extern int n;
typedef int A[2][n]; /* ERROR */ /* DIAG(SDCC, 289) */
#endif

#ifdef TEST7
/* An array of unknown bound is incomplete, not variably modified. */
extern int a[];
#endif
