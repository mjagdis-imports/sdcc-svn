/* N3886 6.5.5p4: a pointer may not be cast to floating type. */

/* GCC may also warn about the missing return after rejecting the cast. */
#ifdef __GNUC__
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif

#ifdef TEST1
int *pointer;
float test(void)
{
  return (float)pointer; /* ERROR */ /* DIAG(SDCC, 373) */
}
#endif

#ifdef TEST2
float test(void)
{
  return (float)"x"; /* ERROR */ /* DIAG(SDCC, 373) */
}
#endif

#ifdef TEST3
int array[2];
float test(void)
{
  return (float)array; /* ERROR */ /* DIAG(SDCC, 373) */
}
#endif

#ifdef TEST4
float test(void)
{
  char array[2];
  return (float)array; /* ERROR */ /* DIAG(SDCC, 373) */
}
#endif

#ifdef TEST5
float test(void)
{
  return (float)(int[2]){1, 2}; /* ERROR */ /* DIAG(SDCC, 373) */
}
#endif

#ifdef TEST6
void f(void);
float test(void)
{
  return (float)f; /* ERROR */ /* DIAG(SDCC, 373) */
}
#endif

#ifdef TEST7
void f(void);
float test(void)
{
  return (float)&f; /* ERROR */ /* DIAG(SDCC, 373) */
}
#endif

#ifdef TEST8
void (*pointer)(void);
float test(void)
{
  return (float)pointer; /* ERROR */ /* DIAG(SDCC, 373) */
}
#endif
