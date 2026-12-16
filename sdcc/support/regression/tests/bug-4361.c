/* bug-4361.c
   An issue in z80 codegen.
 */

#include <testfwk.h>

#include <stdint.h>
#include <string.h>

uint8_t use(char *a);

uint8_t f(uint8_t n, char **argv)
{
    uint8_t i, rc = 0;

    for (i = 0; i < n; i++) {
        if (!strchr(argv[i], '='))
            return 1;
        rc |= use(argv[i]);
    }
    return rc;
}

void testBug(void)
{
    char equal[] = "-=";
    char noequal[] = "-+";

    char *argv_equal[] = {equal, equal};
    char *argv_noequal[] = {equal, noequal};
    
    ASSERT(f(2, argv_equal) == '-');
    ASSERT(f(2, argv_noequal) == 1);
}

uint8_t use(char *a)
{
    return *a;
}

