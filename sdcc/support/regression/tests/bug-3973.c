/* bug-3973.c
   String literals used as initialisers for file-scope pointers of
   certain pointee types emitted the low bytes of an internal host
   heap pointer instead of a reference to the string's symbol.  The
   emitted data depended on the host's address layout, so repeated
   compiles of the same source produced different (and wrong) pointer
   initialisers.  Bug #3973 reports the void * case.

   The literal value keeps the string's symbol name alongside the host
   pointer in its numeric CVAL; printIvalPtr() diverted only char- and
   unsigned-int pointees to the string output and printed the CVAL for
   everything else.  The fix uses the string-pointer emitter for
   named literals, retaining strings that are referenced only through
   non-character pointers.  The pic14 port had the same defect.

   Initialise a void pointer from a wide string, then read the string
   through wchar_t rather than assuming the width or signedness of long.
   Use a constant structure to test the original narrow-string case.
   The narrow-string cast to long * is tested only on SDCC targets,
   where alignment requirements are one byte.
  */

#include <testfwk.h>
#include <stddef.h>

const struct
{
    const char *pnarrow;
    const void *pvoid;
    const void *pwide;
} strings = {"abc", "def", L"\u2018\u03A7\u2060X\u2019"};
#ifdef __SDCC
const long *pnarrow32 = (const long *) "abc";
#endif

void
testBug (void)
{
    const wchar_t *wide = strings.pwide;

    ASSERT (wide[0] == L'\u2018');
    ASSERT (wide[1] == L'\u03A7');
    ASSERT (wide[2] == L'\u2060');
    ASSERT (wide[3] == L'X');
    ASSERT (wide[4] == L'\u2019');
    ASSERT (wide[5] == 0);
    ASSERT (strings.pnarrow[0] == 'a');
    ASSERT (strings.pnarrow[1] == 'b');
    ASSERT (strings.pnarrow[2] == 'c');
    ASSERT (strings.pnarrow[3] == 0);
    ASSERT (((const char *) strings.pvoid)[0] == 'd');
    ASSERT (((const char *) strings.pvoid)[1] == 'e');
    ASSERT (((const char *) strings.pvoid)[2] == 'f');
    ASSERT (((const char *) strings.pvoid)[3] == 0);
#ifdef __SDCC
    ASSERT (((const char *) pnarrow32)[0] == 'a');
    ASSERT (((const char *) pnarrow32)[3] == 0);
#endif
}
