/* A designation cannot select a subobject of a scalar. */
#ifdef __SDCC
#pragma std_c11
#endif

void unrelated (void);

#ifdef TEST1
int object = {[0] = 1}; /* ERROR */
#endif

#ifdef TEST2
int object = {.member = 1}; /* ERROR */
#endif

#ifdef TEST3
void test(void)
{
  int object = {[0] = 1}; /* ERROR */
}
#endif

#ifdef TEST4
void test(void)
{
  int object = {.member = 1}; /* ERROR */
}
#endif

#ifdef TEST5
int *object = {[0] = 0}; /* ERROR */
#endif

#ifdef TEST6
int *object = {.member = 0}; /* ERROR */
#endif

#ifdef TEST7
void test(void)
{
  int *object = {[0] = 0}; /* ERROR */
}
#endif

#ifdef TEST8
void test(void)
{
  int *object = {.member = 0}; /* ERROR */
}
#endif

#ifdef TEST9
int array[1] = {{[0] = 1}}; /* ERROR */
#endif

#ifdef TEST10
struct S { int member; }; struct S object = {{.member = 1}}; /* ERROR */
#endif

#ifdef TEST11
void test(void)
{
  int array[1] = {{[0] = 1}}; /* ERROR */
}
#endif

#ifdef TEST12
void test(void)
{
  struct S { int member; };
  struct S object = {{.member = 1}}; /* ERROR */
}
#endif

#ifdef TEST13
void test(void)
{
  (void)(int){[0] = 1}; /* ERROR */
}
#endif

#ifdef TEST14
void test(void)
{
  (void)(int *){.member = 0}; /* ERROR */
}
#endif

#ifdef TEST15
int object = {[0] = {1}}; /* ERROR */
#endif

#ifdef TEST16
void test(void)
{
  static int object = {.member = 1}; /* ERROR */
}
#endif

#ifdef TEST17
int object = {1};
#endif

#ifdef TEST18
int *object = {0};
#endif

#ifdef TEST19
int array[2] = {[1] = 2};
#endif

#ifdef TEST20
struct S { int member; }; struct S object = {.member = 1};
#endif

#ifdef TEST21
struct S { int member; }; struct S object = {.member = {1}}; /* WARNING(GCC) */
#endif

#ifdef TEST22
int array[2] = {[1] = {2}}; /* WARNING(GCC) */
#endif

#ifdef TEST23
struct S { int array[2]; }; struct S object = {.array[1] = 3};
#endif

#ifdef TEST24
struct S { int member; }; struct S array[2] = {[1].member = 4};
#endif

#ifdef TEST25
int test(void)
{
  struct S { int member; };
  struct S object = {.member = {1}}; /* WARNING(GCC) */
  return object.member;
}
#endif

#ifdef TEST26
int test(void)
{
  int array[2] = {[1] = {2}}; /* WARNING(GCC) */
  return array[1];
}
#endif

#ifdef TEST27
int test(void)
{
  struct S { int array[2]; };
  struct S object = {.array[1] = 3};
  return object.array[1];
}
#endif

#ifdef TEST28
int test(void)
{
  struct S { int member; };
  struct S array[2] = {[1].member = 4};
  return array[1].member;
}
#endif

#ifdef TEST29
union U { int member; char c; }; union U object = {.member = {5}}; /* WARNING(GCC) */
#endif

#ifdef TEST30
int test(void)
{
  union U { int member;
  char c; };
  union U object = {.member = {5}}; /* WARNING(GCC) */
  return object.member;
}
#endif

#ifdef TEST31
int * test(void)
{
  int *pointer = (int *){0};
  return pointer;
}
#endif

#ifdef TEST32
int test(void)
{
  int object = (int){1};
  return object;
}
#endif


#ifdef TEST33
struct S { int member; }; struct S object = {.member[0] = 1}; /* ERROR */
#endif

#ifdef TEST34
void test(void)
{
  struct S { int member; };
  struct S object = {.member[0] = 1}; /* ERROR */
}
#endif

#ifdef TEST35
int array[1] = {[0][0] = 1}; /* ERROR */
#endif

#ifdef TEST36
void test(void)
{
  int array[1] = {[0][0] = 1}; /* ERROR */
}
#endif

#ifdef TEST37
/* Braced designation of an anonymous union alternative is valid. */
struct S { int n; union { int x; int y; }; };
struct S object = {1, {.y = 2}};
#endif

#ifdef TEST38
struct S { int n; union { int x; int y; }; };
void test(void)
{
  struct S object = {1, {.y = 2}};
  (void)object;
}
#endif

#ifdef TEST39
/* A designator on the aggregate is not a scalar designator. */
struct S { int n; union { int x; int y; }; };
struct S object = {.n = 1, .y = 2};
#endif

#ifdef TEST40
struct S { int n; union { int x; int y; }; };
struct S objects[2] = {[1] = {1, {.y = 2}}};
#endif

#ifdef TEST41
/* A designator cannot name a member of a named structure alternative. */
struct S { union { struct { int b; } a; int c; }; };
struct S object = {{.b = 1}}; /* ERROR(SDCC) */
#endif

#ifdef TEST42
struct S { union { struct { int b; } a; int c; }; };
void test(void)
{
  struct S object = {{.b = 1}}; /* ERROR(SDCC) */
  (void)object;
}
#endif

#ifdef TEST43
struct S { union { struct { int b; } a; int b; }; };
struct S object = {{.b = 1}};
#endif

#ifdef TEST44
struct S { union { struct { int b; } a; int b; }; };
void test(void)
{
  int size = sizeof((struct S){{.a = {.b = 1}}});
  (void)size;
}
#endif

#ifdef TEST45
struct S { union { struct { int x; int y; } a; int z; }; };
struct S object = {{1, 2}};
#endif

#ifdef TEST46
struct S { union { struct { int x; int y; } a; int z; }; };
void test(void)
{
  int size = sizeof((struct S){{{1, 2}}});
  (void)size;
}
#endif

#ifdef TEST47
struct S { union { int only; }; };
struct S object = {{.only = 1}};
#endif

#ifdef TEST48
/* A named union has already consumed its own braces. */
union U { int a; int b; };
union U object = {{.a = 1}}; /* ERROR */
#endif

#ifdef TEST49
union U { int a; int b; };
void test(void)
{
  union U object = {{.a = 1}}; /* ERROR */
  (void)object;
}
#endif

#ifdef TEST50
struct S { union { struct { int x; int y; } a; int z; }; };
void test(void)
{
  int size = sizeof((struct S){{.a.y = 1}});
  (void)size;
}
#endif

#ifdef TEST51
struct S { union { int a[2]; int z; }; };
void test(void)
{
  int size = sizeof((struct S){{.a[1] = 1}});
  (void)size;
}
#endif

#ifdef TEST52
struct S { union { struct { int x; int y; }; int z; }; int tail; };
struct S object = {{.y = 1}, 2};
#endif

#ifdef TEST53
struct S { union { struct { int x; int y; }; int z; }; int tail; };
void test(void)
{
  struct S object = {{.y = 1}, 2};
  (void)object;
}
#endif

#ifdef TEST54
/* Bit-fields are scalar subobjects too. */
struct S { unsigned bits:4; };
struct S object = {{.bits = 1}}; /* ERROR */
#endif

#ifdef TEST55
struct S { unsigned bits:4; };
void test(void)
{
  struct S object = {{.bits = 1}}; /* ERROR */
  (void)object;
}
#endif

#ifdef TEST56
struct S { union { unsigned :1; int x; int y; }; };
struct S object = {{.y = 1}};
#endif

#ifdef TEST57
struct S { union { unsigned :1; int x; int y; }; };
void test(void)
{
  struct S object = {{.y = 1}};
  (void)object;
}
#endif

#ifdef TEST58
/* Constraint checking must not depend on emitting the initialised object. */
void test(void)
{
  (void)sizeof((int){.member = 1}); /* ERROR */
}
#endif

#ifdef TEST59
void test(void)
{
  (void)sizeof((int){[0] = 1}); /* ERROR */
}
#endif

#ifdef TEST60
/* The current object after brace elision is still a scalar. */
struct S { struct { int x; int y; } a; int tail; };
struct S object = {1, {.bad = 2}}; /* ERROR */
#endif

#ifdef TEST61
struct S { struct { int x; int y; } a; int tail; };
void test(void)
{
  struct S object = {1, {.bad = 2}}; /* ERROR */
  (void)object;
}
#endif

#ifdef TEST62
/* A designator resets the current object; the next entry resumes there. */
struct S { int a[2]; int tail; };
struct S object = {.a[0] = 1, {.bad = 2}}; /* ERROR */
#endif

#ifdef TEST63
struct S { int a[2]; int tail; };
void test(void)
{
  struct S object = {.a[0] = 1, {.bad = 2}}; /* ERROR */
  (void)object;
}
#endif

#ifdef TEST64
/* A structure expression consumes its whole subobject. */
struct I { int x; int y; };
struct S { struct I first; struct { int n; } second; };
void test(void)
{
  struct I first = {1, 2};
  struct S object = {first, {.n = 3}};
  (void)object;
}
#endif

#ifdef TEST65
/* A string consumes the character array, not its first element. */
struct S { char text[2]; struct { int n; } next; };
struct S object = {"a", {.n = 3}};
#endif

#ifdef TEST66
/* Brace elision advances through the inner array before the next member. */
struct S { int a[2]; struct { int n; } next; };
void test(void)
{
  int size = sizeof((struct S){1, 2, {.n = 3}});
  (void)size;
}
#endif

#ifdef TEST67
/* Each level of an anonymous aggregate retains ownership of its braces. */
struct S { union { union { int x; int y; }; int z; }; };
void test(void)
{
  int size = sizeof((struct S){{{.y = 1}}});
  (void)size;
}
#endif

#ifdef TEST68
/* An expression for an inner structure does not consume its enclosing one. */
struct I { int x; };
struct O { struct I first; int scalar; };
struct R { struct O first; struct { int z; } next; };
void test(void)
{
  struct I first = {1};
  int size = sizeof((struct R){first, {.z = 2}, {.z = 3}}); /* ERROR */
  (void)size;
}
#endif

#ifdef TEST69
struct I { int x; };
struct O { struct I first; int scalar; };
struct R { struct O first; struct { int z; } next; };
void test(void)
{
  struct I first = {1};
  int size = sizeof((struct R){first, {2}, {.z = 3}});
  (void)size;
}
#endif

#ifdef TEST70
/* A string initialises one inner character array, not the outer array. */
struct S { char a[2][2]; int tail; };
void test(void)
{
  int size = sizeof((struct S){"a", {[0] = 'b'}, 3});
  (void)size;
}
#endif

#ifdef TEST71
/* Explicit braces around the outer array retain the same object context. */
struct S { char a[2][2]; int tail; };
void test(void)
{
  int size = sizeof((struct S){{{[0] = 'a'}, "b"}, 3});
  (void)size;
}
#endif

#ifdef TEST72
/* After the inner arrays, the next braced object is the scalar tail. */
struct S { char a[2][2]; int tail; };
void test(void)
{
  int size = sizeof((struct S){"a", "b", {.bad = 3}}); /* ERROR */
  (void)size;
}
#endif

#ifdef TEST73
/* A designator of the wrong kind retains the existing generic diagnostic. */
struct S { int member; };
struct S object = {[0] = 1}; /* ERROR */
#endif

#ifdef TEST74
int array[1] = {.member = 1}; /* ERROR */
#endif
