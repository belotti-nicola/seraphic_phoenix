#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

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

    size_t computed_len = spss_length(&string_big);
    size_t expected_len = BIG_BUFFER - 1;

    if ( computed_len != expected_len )
    {
        SP_TEST_ERROR("Computed length(%ld) is different from expected(%ld)",computed_len,expected_len);
        return 1;
    }

    for ( int i = 0 ; i < BIG_BUFFER - 1 ; i++)
    {
        char computed_c = string_big.heap_string.heap[ i ];
        char expected_c = big_buffer[i];

        if ( computed_c != expected_c )
        {
            SP_TEST_ERROR("Computed char is different from expected one at iteration %d.",i);
            SP_TEST_ERROR("Computed: %02X", (unsigned char)computed_c);
            SP_TEST_ERROR("Expected: %02X", (unsigned char)expected_c);
            return 1;
        }
    }

    if ( string_big.heap_string.heap[ BIG_BUFFER - 1 ] != '\0' )
    {
        SP_TEST_ERROR("Termination char is not present!");
        return 1;
    } 

    spss_destroy(&string_big);

    SP_TEST_INFO("Test success.");
    return 0;
}

