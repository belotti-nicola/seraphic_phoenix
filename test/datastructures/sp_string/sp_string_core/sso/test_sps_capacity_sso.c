#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

#include <string.h>

#define SSO_BUFFER "1234"

int main()
{
    sp_string_t string_sso = spss_create(SSO_BUFFER);

    size_t computed_size = spss_capacity(&string_sso);
    size_t expected_size = SP_SSO_SIZE - 1;

    if ( computed_size != expected_size )
    {
        SP_TEST_ERROR("Computed size(%ld) differs from expected one(%ld)",computed_size,expected_size);
        return 1;
    }

    spss_destroy(&string_sso);

    return 0;
}

