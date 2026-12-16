/* Bug #4355: casts with a void operand. */

#ifdef TEST1C99
/* Casting a void expression to void is valid. */
void g (void);

void
f (void)
{
  (void)g ();
}
#endif

#ifdef TEST2C99
/* Casting a void expression to an integer type is invalid. */
void g (void);

void
f (void)
{
  (int)g (); /* ERROR */ /* DIAG(SDCC, 124) */
}
#endif
