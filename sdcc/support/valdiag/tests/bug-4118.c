/* Invalid constexpr parameters must diagnose and recover without a crash. */
// The annotation /* DIAG(SDCC, 198) */ checks the diagnostic number.
#ifdef __SDCC
#pragma std_c23
#endif

#ifdef TEST1
/* Using an invalid scalar parameter as a return value must not crash. */
int f (constexpr int x) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return x;
}
#endif

#ifdef TEST2
/* Comparing an invalid scalar parameter must not crash. */
int f (constexpr int x) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return x == 1;
}
#endif

#ifdef TEST3
/* Converting an invalid scalar parameter to bool must not crash. */
_Bool f (constexpr int x) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return x;
}
#endif

#ifdef TEST4
/* Dereferencing an invalid pointer parameter must recover safely. */
int f (constexpr int *p) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return *p;
}
#endif

#ifdef TEST5
/* Indexing an invalid array parameter must recover safely. */
int f (constexpr int p[2]) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return p[0];
}
#endif

#ifdef TEST6
/* Calling an invalid function-pointer parameter must recover safely. */
int f (constexpr int (*p)(void)) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return p ();
}
#endif

#ifdef TEST7
/* An unused invalid parameter still requires the storage-class error. */
int f (constexpr int x) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return 1; /* WARNING */
}
#endif

#ifdef TEST8
/* The storage-class rule also applies to a declaration without a body. */
int f (constexpr int x); /* ERROR */ /* DIAG(SDCC, 198) */
#endif

#ifdef TEST9
/* An unnamed scalar parameter still requires the storage-class error. */
int f (constexpr int); /* ERROR */ /* DIAG(SDCC, 198) */
#endif

#ifdef TEST10
/* An unnamed pointer parameter requires the same storage-class error. */
int f (constexpr int *); /* ERROR */ /* DIAG(SDCC, 198) */
#endif

#ifdef TEST11
/* A plain parameter remains a valid test case. */
int f (int x)
{
  return x;
}
#endif

#ifdef TEST12
/* A const-qualified parameter remains a valid test case. */
int f (const int x)
{
  return x;
}
#endif

#ifdef TEST13
/* Register is a permitted parameter storage class. */
int f (register int x)
{
  return x;
}
#endif

#ifdef TEST14
/* A local constexpr object is valid; it is not a parameter. */
int f (void)
{
  constexpr int y = 3;
  return y;
}
#endif

#ifdef TEST15
/* A file-scope constexpr object is valid; it is not a parameter. */
constexpr int n = 3;
int f (void)
{
  return n;
}
#endif


#ifdef TEST16
/* A scalar typedef must not hide an invalid constexpr parameter. */
typedef int I;
int f (constexpr I x) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return x;
}
#endif

#ifdef TEST17
/* A pointer typedef must not hide an invalid constexpr parameter. */
typedef int *P;
int f (constexpr P p) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return *p;
}
#endif

#ifdef TEST18
/* A function typedef must not hide an invalid constexpr parameter. */
typedef int F (void);
int f (constexpr F p) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return p ();
}
#endif

#ifdef TEST19
/* A function-pointer typedef must not hide an invalid constexpr parameter. */
typedef int (*P)(void);
int f (constexpr P p) /* ERROR */ /* DIAG(SDCC, 198) */
{
  return p ();
}
#endif

#ifdef TEST20
/* An ordinary pointer typedef parameter remains valid. */
typedef int *P;
int f (P p)
{
  return *p;
}
#endif

#ifdef TEST21
/* A function typedef parameter must still adjust to a pointer. */
typedef int F (void);
int f (F p)
{
  return p ();
}
#endif

#ifdef TEST22
/* An ordinary function-pointer typedef parameter remains valid. */
typedef int (*P)(void);
int f (P p)
{
  return p ();
}
#endif
