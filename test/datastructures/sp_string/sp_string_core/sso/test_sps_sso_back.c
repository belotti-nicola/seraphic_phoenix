#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

#include <string.h>

#include <stdbool.h>

#define BUFFER "1234567890123"

int main()
{
    sp_string_t string_sso = spss_create(BUFFER);

    if ( spss_back(&string_sso) != '3' )
    {
        return 1;
    }

    spss_destroy(&string_sso);

    SP_TEST_INFO("Test success.");
    return 0;
}

