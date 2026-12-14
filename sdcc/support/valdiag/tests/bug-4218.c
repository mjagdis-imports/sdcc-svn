/* Casts to function types (bug #4218). */

typedef int F (void);

#ifdef TEST1
/* Casting a function pointer to the function type itself is invalid. */
void f (F *p)
{
  (F)p; /* ERROR */ /* DIAG(SDCC, 36) */
}
#endif

#ifdef TEST2
/* Adding * to the destination type makes the same cast valid. */
void f (F *p)
{
  (F *)p;
}
#endif
