/* Bug #4343: identifiers of variably modified type cannot have linkage. */

#ifdef TEST1
/* Block scope does not make a variably modified declaration with linkage valid. */
void f (int n)
{
  extern int (*p)[n]; /* ERROR */ /* DIAG(SDCC, 383) */
  (void)p;
}
#endif

#ifdef TEST2
/* A block-scope extern pointer may point to an array of constant bound. */
void f (void)
{
  extern int (*p)[3];
  (void)p;
}
#endif
