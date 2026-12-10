#include <stdbool.h>
#include <stddef.h>

#include "internal/datastructures/sp_string/sp_string_core.h"
#include "test_utils.h"

extern void* __real_malloc(size_t size);
bool force_malloc_fail = false;

void* __wrap_malloc(size_t size) 
{
    if (force_malloc_fail) {
        return NULL;
    }
    return __real_malloc(size);
}

#define BUFFER_SIZE 1024

int main(void) {

    char buffer[BUFFER_SIZE] = {0};
    for ( size_t i = 0 ; i < BUFFER_SIZE ; i++ )
    {
        buffer[i] = 'a';
    }
    buffer[BUFFER_SIZE - 1] = '\0';

    force_malloc_fail = true;
    sp_string_t string = spss_create(buffer);
    force_malloc_fail = false;

    size_t computed_size = spss_length(&string);
    size_t expected_size = 0 ;
    if (   computed_size != expected_size )
    {
        SP_TEST_INFO("Error! Expected size is %zu, found %zu instead.", expected_size, computed_size);
        return 1;
    }

    size_t computed_size_concrete = string.size ;
    size_t expected_size_concrete = SP_STRING_GENERIC_FLAG; // 0x4000000000000000    
    if (   computed_size_concrete != expected_size_concrete )
    {
        SP_TEST_INFO("Error! Expected bit representation is %zu, found %zu instead.", computed_size_concrete, expected_size_concrete);
        return 1;
    }
    
    return 0;
}