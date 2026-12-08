#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

#include <string.h>
#include <stdbool.h>

#define SUFFIX          "1234"
#define BIG_STRING_SIZE  1500

int main()
{
    char big_buffer[BIG_STRING_SIZE+1] = {0};
    for ( int i = 0 ; i < BIG_STRING_SIZE+1 ; i ++ )
    {
        big_buffer[ i ] = 'a';
    }
    big_buffer[ BIG_STRING_SIZE ] = '\0';

    sp_string_t string = spss_create(big_buffer);

    if ( spss_nappend_cstr(&string,SUFFIX,strlen(SUFFIX)) == false )
    {
        SP_TEST_ERROR("Append failed.");
        return 1;
    }

    size_t computed_cap = spss_capacity(&string);
    size_t expected_cap = BIG_STRING_SIZE + BIG_STRING_SIZE / 2 - 1;
    if ( computed_cap != expected_cap )
    {
        SP_TEST_ERROR("Computed capacityu(%ld) differs from expected one(%ld)",computed_cap,expected_cap);
        return 1;
    }

    size_t available_data  = spss_length(&string);
    size_t  expected_data  = strlen(SUFFIX) + BIG_STRING_SIZE ;
    if (   available_data != expected_data )
    {
        SP_TEST_ERROR("Computed size(%ld) differs from expected one(%ld)",available_data,expected_data);
        return 1;
    }

    size_t prefix_size = BIG_STRING_SIZE ;
    for ( size_t i = 0 ; i < prefix_size - 1 ; i++)
    {   
        char computed_c = string.heap_string.heap[ i ];
        char expected_c = big_buffer[i];

        if ( computed_c != expected_c )
        {
            SP_TEST_ERROR("Computed char is different from expected one at iteration %ld.",i);
            SP_TEST_ERROR("Computed: %02X", (unsigned char)computed_c);
            SP_TEST_ERROR("Expected: %02X", (unsigned char)expected_c);
            return 1;
        }
    }
    
    size_t suffix_size = strlen(SUFFIX) ;
    for ( size_t i = 0 ; i < suffix_size - 1 ; i++)
    {   
        char computed_c = string.heap_string.heap[ i ];
        char expected_c = big_buffer[i];

        if ( computed_c != expected_c )
        {
            SP_TEST_ERROR("Computed char is different from expected one at iteration %ld.",i);
            SP_TEST_ERROR("Computed: %02X", (unsigned char)computed_c);
            SP_TEST_ERROR("Expected: %02X", (unsigned char)expected_c);
            return 1;
        }
    }

    char termination_c = string.heap_string.heap[ available_data ];
    if ( termination_c != '\0' )
    {
        SP_TEST_ERROR("Termination char is not present!");
        SP_TEST_ERROR("Found: %02X", (unsigned char)termination_c);
        return 1;
    } 

    spss_destroy(&string);

    return 0;
}

