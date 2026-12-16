/* Rejections at the boundary of constexpr expression evaluation. */
#ifdef __SDCC
#pragma std_c23
#elif !defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

void unrelated (void);

#ifndef SKIP_C23
#ifdef TEST1
/* A runtime operand prevents this from being a constant initialiser. */
int f (int x)
{
  constexpr int c = 3;
  constexpr int invalid = x + c; /* ERROR(SDCC) */ /* IGNORE(GCC) */
  return invalid;
}
#endif

#ifdef TEST2
/* A named constexpr object cannot be modified. */
void f (void)
{
  constexpr int c = 3;
  ++c; /* ERROR(SDCC) */ /* IGNORE(GCC) */
}
#endif
#endif
