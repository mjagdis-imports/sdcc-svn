/* Bug #4137: _Countof requires an operand of complete array type. */

#ifdef __SDCC
#pragma std_c2y

#ifdef TEST1
/* A parenthesised void type name is not an array type. */
unsigned f (void)
{
  return _Countof (void); /* ERROR(SDCC) */ /* DIAG(SDCC, 307) */
}
#endif

#ifdef TEST2
/* A typedef still denotes the same invalid void type. */
typedef void V;
unsigned f (void)
{
  return _Countof (V); /* ERROR(SDCC) */ /* DIAG(SDCC, 307) */
}
#endif

#ifdef TEST3
/* The expression form must also diagnose an operand of void type. */
void g (void);
unsigned f (void)
{
  return _Countof (g ()); /* ERROR(SDCC) */ /* DIAG(SDCC, 307) */
}
#endif

#ifdef TEST4
/* A complete array type name gives an integer constant element count. */
static_assert (_Countof (int[3]) == 3);
#endif

#else
typedef int countof_requires_c2y;
#endif
