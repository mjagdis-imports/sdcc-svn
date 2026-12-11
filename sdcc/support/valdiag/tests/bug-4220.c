/* Bug #4220: a later definition must not complete a local object retroactively. */

#ifdef TEST1
int test (void)
{
  struct S object; /* ERROR */
  struct S { int member; };
  return sizeof object;
}
#endif

#ifdef TEST2
int test (void)
{
  union U object; /* ERROR */
  union U { int member; };
  return sizeof object;
}
#endif

#ifdef TEST3
int test (void)
{
  struct S object; /* ERROR */
  struct S { int member; };
  object.member = 7;
  return object.member;
}
#endif

#ifdef TEST4
/* A later declaration in the same declarator list cannot rescue the first. */
int test (void)
{
  struct S first, *second; /* ERROR */
  struct S { int member; };
  return sizeof first + sizeof second;
}
#endif

#ifdef TEST5
/* A static block-scope object has no linkage either. */
int test (void)
{
  static struct S object; /* ERROR */
  struct S { int member; };
  return sizeof object;
}
#endif

#ifdef TEST6
/* Extern declarations are permitted while the type is incomplete. */
extern struct S object;
int test (void)
{
  extern struct S object;
  (void)&object;
  struct S { int member; };
  return 0;
}
#endif

#ifdef TEST7
/* Pointer objects are complete even when the pointed-to type is not. */
int test (void)
{
  struct S *object = 0;
  struct S { int member; };
  return object == 0;
}
#endif

#ifdef TEST8
/* Completing the tag before the object declaration is valid. */
int test (void)
{
  struct S { int member; };
  struct S object;
  object.member = 3;
  return object.member;
}
#endif

#ifdef TEST9
/* Both structure and union definitions before use are valid. */
int test (void)
{
  union U { int member; };
  union U object;
  object.member = 3;
  return object.member;
}
#endif

#ifdef TEST10
/* An incomplete type can be named by typedef. */
int test (void)
{
  typedef struct S S;
  struct S { int member; };
  S object;
  object.member = 3;
  return object.member;
}
#endif

#ifdef TEST11
/* A local array bound can be deduced from its initializer. */
int test (void)
{
  int values[] = { 1, 2 };
  return values[1];
}
#endif
