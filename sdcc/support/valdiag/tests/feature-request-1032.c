/* Type-based aliasing in _Optional analysis (feature request #1032). */

#pragma std_c23
#pragma strictaliasing

#ifdef TEST1
/* Incompatible stored pointer types let strict aliasing retain the non-null fact. */
void different_pointer_type_cannot_alias(_Optional int **pp,
                                         _Optional float **fpp)
{
  if (!*pp)
    return;
  *fpp = nullptr;
  **pp = 1;
}
#endif

#ifdef TEST2
/* The write uses the type of *fpp, not the type of *pp2. */
void incompatible_pointer_cast(_Optional int **pp1, _Optional int **pp2)
{
  _Optional float **fpp;

  if (!*pp1)
    return;
  fpp = (_Optional float **)pp2;
  *fpp = nullptr;
  **pp1 = 1;
}
#endif

#ifdef TEST3
struct different_pointer_member
{
  _Optional float *p;
};

/* Aggregate assignment becomes a __builtin_memcpy call before this
   analysis. Calls still discard indirect facts conservatively. */
void different_aggregate_assignment_remains_conservative(_Optional int **pp,
                                           struct different_pointer_member *object)
{
  struct different_pointer_member zero = {nullptr};

  if (!*pp)
    return;
  *object = zero;
  **pp = 1; /* WARNING */
}
#endif

#ifdef TEST4
/* A plain char write can alter the representation of the pointer object. */
void plain_character_write_may_alias(_Optional int **pp, char *bytes)
{
  if (!*pp)
    return;
  *bytes = 0;
  **pp = 1; /* WARNING */
}
#endif

#ifdef TEST5
/* A signed char write can alter the representation of the pointer object. */
void signed_character_write_may_alias(_Optional int **pp,
                                      signed char *bytes)
{
  if (!*pp)
    return;
  *bytes = 0;
  **pp = 1; /* WARNING */
}
#endif

#ifdef TEST6
/* Under C23, the ability to convert between void * and other object pointer
   types does not make those pointer types compatible. Revisit this expectation
   if enhanced type variance changes that rule in C2y. */
void void_pointer_type_cannot_alias(_Optional int **pp,
                                    _Optional void **vpp)
{
  if (!*pp)
    return;
  *vpp = nullptr;
  **pp = 1;
}
#endif

#ifdef TEST7
/* The signed/unsigned aliasing exception does not extend to pointers to those types. */
void signed_and_unsigned_pointer_types_cannot_alias(
  _Optional signed int **spp, _Optional unsigned int **upp)
{
  if (!*spp)
    return;
  *upp = nullptr;
  **spp = 1;
}
#endif

#ifdef TEST8
/* A restrict qualifier on the stored pointer type does not rule out aliasing. */
typedef _Optional int *restrict restricted_optional_int_pointer;

void restrict_qualified_pointer_object_may_alias(
  _Optional int **pp, restricted_optional_int_pointer *rpp)
{
  if (!*pp)
    return;
  *rpp = nullptr;
  **pp = 1; /* WARNING */
}
#endif

#ifdef TEST9
/* Casting to a pointer to a restrict-qualified pointer does not rule out aliasing. */
typedef _Optional int *restrict restricted_optional_int_pointer;

void restrict_qualified_cast_does_not_prevent_alias(
  _Optional int **pp1, _Optional int **pp2)
{
  if (!*pp1)
    return;
  *(restricted_optional_int_pointer *)pp2 = nullptr;
  **pp1 = 1; /* WARNING */
}
#endif

#ifdef TEST10
/* Different _Optional qualification of the referent distinguishes the stored
   pointer types for this analysis. */
void pointers_differ_only_in_referenced_optionality (_Optional int **pp, int **qp)
{
  if (!*pp)
    return;
  *qp = nullptr;
  **pp = 1;
}
#endif

#ifdef TEST11
/* An unsigned char write can alter the representation of the pointer object. */
void unsigned_character_write_may_alias(_Optional int **pp,
                                        unsigned char *bytes)
{
  if (!*pp)
    return;
  *bytes = 0;
  **pp = 1; /* WARNING */
}
#endif

#ifdef TEST12
/* Apply the same aliasing rule when dereferencing the converted address
   directly, without first assigning it to a local variable. */
void incompatible_pointer_cast_in_lvalue (_Optional int **pp1, _Optional int **pp2)
{
  if (!*pp1)
    return;
  *(_Optional float **)pp2 = nullptr;
  **pp1 = 1;
}
#endif

#ifdef TEST13
#pragma save
#pragma nostrictaliasing

/* With strict aliasing disabled, the store may invalidate the null check. */
void strict_aliasing_disabled (_Optional int **pp, _Optional float **fpp)
{
  if (!*pp)
    return;
  *fpp = nullptr;
  **pp = 1; /* WARNING */
}

#pragma restore

/* Restoring strict aliasing makes the incompatible store non-aliasing again. */
void strict_aliasing_restored (_Optional int **pp, _Optional float **fpp)
{
  if (!*pp)
    return;
  *fpp = nullptr;
  **pp = 1;
}
#endif
