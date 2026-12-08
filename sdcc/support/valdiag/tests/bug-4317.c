/* Bug #4317: simple assignment of a pointer to an integer. */
void unrelated (void);

#ifdef TEST1
void test (int *i, int *j)
{
  *i = *i + j; /* WARNING */
}
#endif

#ifdef TEST2
void test (int *i, int *j)
{
  *i = j; /* WARNING */
}
#endif

#ifdef TEST3
void test (unsigned long *i, int *j)
{
  *i = (unsigned long)j;
}
#endif
