/* Abstract function types for typeof and typeof_unqual (bugs #3916/#3917). */
#ifdef __SDCC
#pragma std_c23
#elif !defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#define SKIP_C23
#endif

/* These tested ports provide the intrinsic __code address space. */
#if defined(__SDCC_mcs51) || defined(__SDCC_pdk14) || defined(__SDCC_mos6502)
#define HAS_CODE_ADDRESS_SPACE
#endif

typedef int nonempty_translation_unit;

/* typeof retains the optional-qualified function type; typeof_unqual removes
   the qualifier, so only the first assignment loses it. */
#ifdef TEST1
#ifdef __SDCC
typedef _Optional typeof(int (float)) TOFRI;
typeof(TOFRI) *pofri3;
typeof_unqual(TOFRI) *pfri;

void function_qualifiers(void)
{
  typeof(int (float)) *pfri2 = pofri3; /* WARNING(SDCC) */
  typeof(int (float)) *pfri3 = pfri;
}
#endif
#endif

/* An ellipsis-only abstract parameter list has no parameter entries. */
#ifdef TEST2
#ifndef SKIP_C23
int ellipsis_only(...);
typeof(int (...)) *pf = ellipsis_only;
typeof_unqual(int (...)) *pfu = ellipsis_only;
typeof(int (*)(...)) pf2 = ellipsis_only;
typeof_unqual(int (*)(...)) pfu2 = ellipsis_only;
/* Use a named function-pointer typedef to keep this test independent
   of bug #4107. */
typedef int (*ellipsis_pointer)(...);
static_assert(_Generic(pf, ellipsis_pointer: 1, default: 0));
static_assert(_Generic(pfu, ellipsis_pointer: 1, default: 0));
static_assert(_Generic(pf2, ellipsis_pointer: 1, default: 0));
static_assert(_Generic(pfu2, ellipsis_pointer: 1, default: 0));
/* Unevaluated calls also check that the variadic property was retained. */
static_assert(sizeof(pf(1, 2L)) == sizeof(int));
static_assert(sizeof(pfu(1, 2L)) == sizeof(int));
static_assert(sizeof(pf2(1, 2L)) == sizeof(int));
static_assert(sizeof(pfu2(1, 2L)) == sizeof(int));
#endif
#endif

#ifdef TEST3
#ifdef HAS_CODE_ADDRESS_SPACE
/* The legacy qualifier-only spelling does not declare a function pointer. */
void test(void)
{
  ((void (__code *)(void))0)(); /* ERROR(SDCC_mcs51 || SDCC_pdk14 || SDCC_mos6502) */
}
#endif
#endif

#ifdef TEST4
#ifdef HAS_CODE_ADDRESS_SPACE
/* An empty final parameter list does not make the legacy spelling valid. */
void test(void)
{
  ((void (__code *)())0)(); /* ERROR(SDCC_mcs51 || SDCC_pdk14 || SDCC_mos6502) */
}
#endif
#endif

#ifdef TEST5
/* A const qualifier does not supply a parameter's base type. */
void test(void)
{
  ((void (const *)(void))0)(); /* ERROR */
}
#endif

#ifdef TEST6
#ifdef __SDCC
/* An optional qualifier does not supply a parameter's base type. */
void test(void)
{
  ((void (_Optional *)(void))0)(); /* ERROR(SDCC) */
}
#endif
#endif

#ifdef TEST7
#ifndef SKIP_C23
/* The ordinary function-pointer spelling remains valid. */
typedef void (*function_pointer)(void);
typeof(void (*)(void)) object;
static_assert(_Generic(object, function_pointer: 1, default: 0));
#endif
#endif

#ifdef TEST8
#if defined(__SDCC) && defined(HAS_CODE_ADDRESS_SPACE)
/* Address-space-qualified parameters still require and retain their types. */
struct S { int member; };
union U { int member; };
typeof(int (__code unsigned *)) unsigned_parameter;
typeof(int (__code long *)) long_parameter;
typeof(int (__code _Bool *)) bool_parameter;
typeof(int (__code struct S *)) struct_parameter;
typeof(int (__code union U *)) union_parameter;
static_assert(_Generic(&unsigned_parameter, int (*)(__code unsigned *): 1, default: 0));
static_assert(_Generic(&long_parameter, int (*)(__code long *): 1, default: 0));
static_assert(_Generic(&bool_parameter, int (*)(__code _Bool *): 1, default: 0));
static_assert(_Generic(&struct_parameter, int (*)(__code struct S *): 1, default: 0));
static_assert(_Generic(&union_parameter, int (*)(__code union U *): 1, default: 0));
#endif
#endif

#ifdef TEST9
#if defined(__SDCC) && defined(HAS_CODE_ADDRESS_SPACE)
/* An address-space qualifier after the base type has the same meaning. */
typeof(int (int __code *)) parameter;
static_assert(_Generic(&parameter, int (*)(__code int *): 1, default: 0));
#endif
#endif
