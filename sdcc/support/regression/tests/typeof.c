/*
   C23 typeof, typeof_unqual
*/

#include <testfwk.h>

#ifdef __SDCC
#pragma std_c23

typeof(7l) l7 = 7;

int typeof_external_function(void);
extern const volatile int typeof_external_object;

static void
gextern(void)
{
	typeof(typeof_external_function()) from_call = 3;
	typeof(typeof_external_object) from_object = 4;
	ASSERT(from_call == 3);
	ASSERT(from_object == 4);
}

/* Bare abstract function type names remain usable in declarations. */
typeof(int ()) f0;
typeof_unqual(int ()) f0;
/* A named function typedef permits reentrant indirect calls without
   requiring attributes in abstract type names. */
typedef int reentrant_function_type(int) __reentrant;
typeof(reentrant_function_type) f;
typeof(reentrant_function_type) *pf = f;
typeof(reentrant_function_type *) pf2 = f;
typeof_unqual(reentrant_function_type) f2;
typeof_unqual(reentrant_function_type) *pf3 = f2;
typeof_unqual(reentrant_function_type *) pf4 = f2;

/* Both qualified and unqualified spellings must remain usable for calls. */
typedef _Optional typeof(reentrant_function_type) optional_function_type;
typeof(optional_function_type) *pof = f;
typeof_unqual(optional_function_type) *pf5 = f;

/* Different parameter types detect reversal in the abstract declarator. */
typeof(int (int, long)) ordered;
typeof_unqual(int (long, int)) ordered_unqual;

int ordered(int first, long second)
{
	return first == 7 && second == 123456L;
}

int ordered_unqual(long first, int second)
{
	return first == 654321L && second == 9;
}

int
f0(void)
{
	return 0;
}

int
f(int i) __reentrant
{
	return i;
}

int
f2(int i) __reentrant
{
	return i;
}

void g0(long l)
{
	typeof_unqual(const int) i = l + 1;
	i++;
	ASSERT(sizeof(i) == sizeof(int));
}

void g1(long l)
{
	typeof_unqual(l + 2) i = l + 1;
	i++;
	ASSERT(sizeof(i) == sizeof(long));
}

void g2(char c)
{
	typeof_unqual(c + 2 /* promoted to int */) i = c + 1;
	i++;
	ASSERT(sizeof(i) == sizeof(int));
}
#endif

void
testTypeof(void)
{
#ifdef __SDCC
	g0(0);
	g1(0);
	g2(0);
	gextern();
	ASSERT(sizeof(l7) == sizeof(long));
	/* A parsed abstract function type must remain callable. */
	ASSERT(f0() == 0);
	/* Named reentrant function and pointer types retain their calling convention. */
	ASSERT(pf(1) == 1);
	ASSERT(pf2(2) == 2);
	ASSERT(pf3(3) == 3);
	ASSERT(pf4(4) == 4);
	/* Optional qualification must not change the call after a non-null check. */
	if (pof)
	{
		ASSERT(pof(5) == 5);
	}
	else
	{
		ASSERT(0);
	}
	ASSERT(pf5(6) == 6);
	/* Reversing the parameter list changes the types or values received here. */
	ASSERT(ordered(7, 123456L));
	ASSERT(ordered_unqual(654321L, 9));
#endif
}
