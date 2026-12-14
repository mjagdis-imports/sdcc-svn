/* Bug #4342: a local array can have variable length when its outer bound is constant. */

#ifdef __SDCC
#pragma std_c23

#ifdef TEST1
/* A non-empty initialiser is not allowed for an array with an inner variable bound. */
void f (int n)
{
  int a[2][n] = {{1}}; /* ERROR(SDCC) */ /* DIAG(SDCC, 290) */
}
#endif

#ifdef TEST2
/* A local object whose inner dimension is variable needs unsupported VLA storage. */
void f (int n)
{
  int a[2][n]; /* ERROR(SDCC) */ /* DIAG(SDCC, 288) */
  (void)a;
}
#endif

#ifdef TEST3
/* A fixed-size local array can have a non-empty initialiser. */
void f (void)
{
  int a[2][3] = {{1}};
  (void)a;
}
#endif

#ifdef TEST4
/* The variable bound behind a pointer does not make the containing array a VLA. */
void f (int n)
{
  int (*a[2])[n] = {0};
  (void)a;
}
#endif

#else
typedef int multidimensional_vla_tests;
#endif
