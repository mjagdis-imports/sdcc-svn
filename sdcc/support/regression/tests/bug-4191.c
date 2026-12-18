/* Exact values and explicit rounding remain valid constexpr initialisers. */
#include <testfwk.h>

#ifdef __SDCC
#pragma std_c23
#elif !defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

#ifndef SKIP_C23
static constexpr float exact = 16777216L;
static constexpr float small_exact = 16777215L;
static constexpr float rounded_explicitly = (float)16777217L;
static constexpr float literal = 0.1f;
static constexpr float negative_power = -16777216L;
static constexpr float signed_minimum = (-9223372036854775807LL - 1);
static constexpr float unsigned_power = 9223372036854775808ULL;
static constexpr long long named_minimum = (-9223372036854775807LL - 1);
static constexpr float from_named_minimum = named_minimum;
struct S { float x; };
static constexpr struct S member = {16777216L};
#endif

void
testExactFloatingInitialisers (void)
{
#ifndef SKIP_C23
  const volatile float *p = &exact;
  ASSERT (*p == 16777216.0f);
  p = &small_exact;
  ASSERT (*p == 16777215.0f);
  p = &rounded_explicitly;
  ASSERT (*p == 16777216.0f);
  p = &literal;
  ASSERT (*p == 0.1f);
  p = &member.x;
  ASSERT (*p == 16777216.0f);
  /* Volatile reads check the stored values at signed and precision boundaries. */
  p = &negative_power;
  ASSERT (*p == -16777216.0f);
  p = &signed_minimum;
  ASSERT (*p == -9223372036854775808.0f);
  p = &unsigned_power;
  ASSERT (*p == 9223372036854775808.0f);
  p = &from_named_minimum;
  ASSERT (*p == -9223372036854775808.0f);
#endif
}
