/* Bug #4344: structure and union members cannot have variably modified type. */

#ifdef TEST1
/* A structure member cannot point to a VLA. GCC treats this as an extension. */
void f (int n)
{
  struct S { int (*p)[n]; }; /* ERROR(SDCC) */ /* DIAG(SDCC, 384) */ /* WARNING(GCC) */
}
#endif

#ifdef TEST2
/* A union member cannot point to a VLA either. GCC treats this as an extension. */
void f (int n)
{
  union U { int (*p)[n]; }; /* ERROR(SDCC) */ /* DIAG(SDCC, 384) */ /* WARNING(GCC) */
}
#endif

#ifdef TEST3
/* Structure and union members may point to arrays with constant bounds. */
enum { n = 3 };
struct S { int (*p)[n]; };
union U { int (*p)[n]; };
#endif

#ifdef TEST4
/* A structure member cannot itself be a VLA. GCC treats this as an extension. */
void f (int n)
{
  /* A preceding member avoids a follow-on flexible-array diagnostic. */
  struct S { int tag; int a[n]; }; /* ERROR(SDCC) */ /* DIAG(SDCC, 384) */ /* WARNING(GCC) */
}
#endif

#ifdef TEST5
/* A union member cannot itself be a VLA. GCC treats this as an extension. */
void f (int n)
{
  union U { int a[n]; }; /* ERROR(SDCC) */ /* DIAG(SDCC, 384) */ /* WARNING(GCC) */
}
#endif

#ifdef TEST6
/* A structure or union may have an array member with a constant bound. */
struct S { int tag; int a[3]; };
union U { int a[3]; };
#endif
