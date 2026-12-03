#include "internal/datastructures/sp_string/sp_string_view.h"
#include "test_utils.h"

#define BUFFER "1234567"

int main()
{
    sp_string_t string = spss_create(BUFFER);

    sp_string_view_t view = spsv_view(&string);

    const char *buffer = spss_cstr(&string);

    if ( buffer != view.ptr ) 
    {
        SP_TEST_ERROR("Buffer differs from view's");
        return 1;
    }

    size_t expected = spss_length(&string);
    size_t computed = view.len;
    if (   expected != computed )
    {
        SP_TEST_ERROR("Buffer differs from view's");
        return 1;
    }

    spss_destroy(&string);

    SP_TEST_INFO("Test success.");
    return 0;
}