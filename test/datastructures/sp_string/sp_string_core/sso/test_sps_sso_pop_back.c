#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

#include <string.h>

#include <stdbool.h>

#define BUFFER "1234567890123"

int main()
{
    sp_string_t string_sso = spss_create(BUFFER);

    bool b  = spss_pop_back(&string_sso);
    if ( b == false )
    {
        SP_TEST_ERROR("Pop back fail.");
        return 1;
    }

    if ( spss_length(&string_sso) != strlen(BUFFER) - 1 )
    {
        SP_TEST_ERROR("Expected size differs from computed one.");
        SP_TEST_ERROR("%ld",spss_length(&string_sso));
        return 1;
    }

    char expected = '2';
    char computed = spss_back(&string_sso);

    if ( computed != expected )
    {
        SP_TEST_ERROR("Expected back character differs from expected one.");
        SP_TEST_ERROR("Computed: %02X", (unsigned char)computed);
        SP_TEST_ERROR("Expected: %02X", (unsigned char)expected);
        return 1;
    }

    spss_destroy(&string_sso);

    SP_TEST_INFO("Test success.");
    return 0;
}

