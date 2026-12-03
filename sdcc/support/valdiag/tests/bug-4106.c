/* Intrinsic address-space qualifiers must be checked in implicit conversions. */

#if defined(__SDCC_r2k) || defined(__SDCC_r4k) || defined(__SDCC_tlcs90) || defined(__SDCC_ez80)

#ifdef TEST1
/* Far addresses cannot be represented by generic pointers on these ports,
   including generic pointers to void. */
void take_void(void *p);
void take_char(char *p);
void take_int(int *p);

void test_direct(__far char *p)
{
  take_void(p); /* ERROR(SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
  take_char(p); /* ERROR(SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
  take_int(p); /* ERROR(SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
}
#endif

#ifdef TEST2
/* The same narrowing must be diagnosed in assignment and return, even when no function parameter conversion is involved. */
char *result;
void test_assign(__far char *p)
{
  result = p; /* ERROR(SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
}
char *test_return(__far char *p)
{
  return p; /* ERROR(SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
}
#endif

#ifdef TEST3
/* Conversion from a generic void pointer to a far pointer is supported.
   Matching far pointers and null pointer constants must also remain valid. */
void take_far_char(__far char *p);
void take_far_void(__far void *p);
__far char *result;
__far char *test_widen(void *p)
{
  __far char *q = p;
  take_far_char(p);
  take_far_void(p);
  take_far_char(q);
  take_far_char(0);
  result = q;
  return q;
}
#endif

#ifdef TEST4
/* Explicit casts remain available when narrowing an address is intentional. */
void take_char(char *p);
void take_void(void *p);
void test_explicit(__far char *p)
{
  char *q = (char *)p;
  void *r = (void *)p;
  take_char(q);
  take_void(r);
  take_char((char *)p);
  take_void((void *)p);
}
char *test_literal(void)
{
  return (char *)(__far char *)0x123456;
}
#endif

#endif

#if defined(__SDCC_mcs51) || defined(__SDCC_ds390) || defined(__SDCC_r2k) || defined(__SDCC_r4k) || defined(__SDCC_tlcs90) || defined(__SDCC_ez80)

#ifdef TEST5
/* Address-space containment does not permit changing the type of a pointer
   stored in another object. Both directions must be diagnosed. */
void take_generic(char **p);
void take_far(__far char **p);
void take_void(void **p);

void test_indirect(__far char *far_pointer, char *generic_pointer)
{
  take_generic(&far_pointer); /* WARNING(SDCC_mcs51 || SDCC_ds390 || SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
  take_far(&generic_pointer); /* ERROR(SDCC_mcs51 || SDCC_ds390 || SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
  take_void(&far_pointer); /* WARNING(SDCC_mcs51 || SDCC_ds390 || SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
}
#endif

#ifdef TEST6
/* The same distinction must survive intervening array declarators. Matching
   arrays of far pointers remain compatible. */
typedef __far char *FarRow[2];
typedef char *GenericRow[2];
void take_generic_row(GenericRow *p);
void take_far_row(FarRow *p);

void test_array(FarRow *p)
{
  take_generic_row(p); /* WARNING(SDCC_mcs51 || SDCC_ds390 || SDCC_r2k || SDCC_r4k || SDCC_tlcs90 || SDCC_ez80) */
  take_far_row(p);
}
#endif

#endif

#if defined(__SDCC_mcs51) || defined(__SDCC_ds390)

#ifdef TEST7
/* Far addresses are contained in the generic address space on these ports.
   Conversion to generic char and void pointers must remain valid. */
void take_char(char *p);
void take_void(void *p);
char *result;
char *test_contained(__far char *p)
{
  char *q = p;
  take_char(p);
  take_void(p);
  result = p;
  return q;
}
#endif

#endif

/* Keep unsupported target/test combinations nonempty. */
extern int bug_4106;
