/** bug-3778.c: Issue in memory allocation for compound literal initialisers.
*/

#include <testfwk.h>

#include <string.h>

typedef struct {const char* text;} wrapper;
void use_value(wrapper v);
void testBugn(void) {
  wrapper value = (wrapper){.text = "not created constant"}; // String was not allocted resulting in link-time error.
  use_value(value);
  use_value( (wrapper){.text = "created constant"} );
}

void use_value(wrapper v) {
  ASSERT(v.text);
}

