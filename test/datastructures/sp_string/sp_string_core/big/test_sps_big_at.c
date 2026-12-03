#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

#include <string.h>

#include <stdbool.h>

#define BIG_BUFFER 4096

int main()
{
    char big_buffer[BIG_BUFFER] = {0};
    for ( int i = 0 ; i < BIG_BUFFER - 1 ; i++ )
    {
        big_buffer[i] = 'a';
    }
    big_buffer[BIG_BUFFER - 1] = '\0';

    sp_string_t string_big = spss_create(big_buffer);

    if ( spss_at(&string_big,100) != 'a' )
    {
        SP_TEST_ERROR("First at fail.");
        return 1;
    }
    
    if ( spss_at(&string_big,500) != 'a' )
    {
        SP_TEST_ERROR("Second at fail.");
        return 1;
    }

    spss_destroy(&string_big);

    SP_TEST_INFO("Test success.");
    return 0;
}

