#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

#include <string.h>
#include <stdbool.h>

#define BIG_BUFFER_SIZE 3200

int main()
{
    char big_buffer[BIG_BUFFER_SIZE] = {0};
    for ( int i = 0 ; i < BIG_BUFFER_SIZE - 1 ; i++ )
    {
        big_buffer[ i ] = 'a';
    }
    big_buffer[ BIG_BUFFER_SIZE - 1 ] = '\0';
    sp_string_t string = spss_create(big_buffer);

    if ( spss_append(&string,&string) == false )
    {
        SP_TEST_ERROR("Append failed.");
        return 1;
    }

    size_t computed_size = spss_length(&string);
    size_t expected_size = BIG_BUFFER_SIZE * 2 - 2;

    if ( computed_size != expected_size )
    {
        SP_TEST_ERROR("Computed size(%ld) differs from expected one(%ld)",computed_size,expected_size);
        return 1;
    }

    size_t offset = 0;
    for ( size_t i = 0 ; i < expected_size ; i++ )
    {
        if ( i <  BIG_BUFFER_SIZE - 1 ) offset = i;
        else                            offset = i - ( BIG_BUFFER_SIZE - 1 );

        char expected_char = big_buffer[ offset ];
        char computed_char = string.heap_string.heap[i];

        if ( computed_char != expected_char)
        {
            SP_TEST_ERROR("Unexpected char at iteration %ld (offset %ld).",i,offset);
            SP_TEST_ERROR("Expected: %02X ( ASCII '%c')", (unsigned char)expected_char,expected_char);
            SP_TEST_ERROR("Computed: %02X ( ASCII '%c')", (unsigned char)computed_char,computed_char);

            return 1;
        }
    }

    if ( string.heap_string.heap[ expected_size ] != '\0' )
    {
        SP_TEST_ERROR("Termination char is not present!");
        return 1;
    }

    spss_destroy(&string);

    return 0;
}

