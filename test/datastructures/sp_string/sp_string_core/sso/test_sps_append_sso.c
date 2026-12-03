#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

#include <stdbool.h>

#define TESTBUFFER "1234567890"

int main()
{
    sp_string_t string = spss_create(TESTBUFFER);

    bool b = spss_append_cstr(&string,TESTBUFFER);
    if ( b == false )
    {
        SP_TEST_ERROR("Could not append string.");
        return 1;
    }

    size_t expected = 20;
    if ( spss_length(&string) != expected )
    {
        SP_TEST_ERROR("Computed length(%ld) is different from expected(%ld)",spss_length(&string),expected);
        return 1;
    }

    spss_destroy(&string);

    return 0;
}

