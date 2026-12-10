#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"


int main()
{
    sp_string_t string = spss_create(NULL);

    size_t computed = string.size;
    if ( computed == 0 ) 
    {
        SP_TEST_ERROR("Size error! %zu", string.size);
        return 1;
    }

    return 0;
}