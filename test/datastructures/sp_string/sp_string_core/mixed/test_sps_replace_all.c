#include "test_utils.h"

#include "string_allocator.h"

#include "internal/formats/sp_csvreader.h"
#include "internal/datastructures/sp_string/sp_string_core.h"

#include "seraphic_phoenix.h"


#include <stdbool.h>

#define RELATIVE_PATH "/data/test_sps_replace_all.csv"
#define TEST_PATH_LEN  256
#define STRING_LEN     1024

bool check_replace_done(const char *original, const char *computed, const char *from, const char *to)
{
    size_t pos =  naive_find(original,from);
    if (   pos == SIZE_MAX ) return false;

    size_t   to_len = strlen(to);
    size_t from_len = strlen(from);
    size_t orig_len = strlen(original);

    if ( pos > 0 )
    {
        for ( size_t i = 0 ; i < pos ; i++ )
        {
            char computed_c  = computed[ i ];
            char expected_c  = original[ i ];
            if ( computed_c != expected_c )
            {
                SP_TEST_ERROR("Error checking left bytes (%ld)",i);
                SP_TEST_ERROR("Computed char: %c %02x",computed_c,(unsigned char)computed_c);
                SP_TEST_ERROR("Expected char: %c %02x",expected_c,(unsigned char)expected_c);
                return false;
            }
        }
    }

    for ( size_t i = 0 ; i < to_len ; i++ )
    {
        char computed_c  = computed[ i + pos ];
        char expected_c  = to[ i ];
        if ( computed_c != expected_c )
        {
            SP_TEST_ERROR("Error checking replaced bytes (%ld)",i);
            SP_TEST_ERROR("Computed char: %c %02x",computed_c,(unsigned char)computed_c);
            SP_TEST_ERROR("Expected char: %c %02x",expected_c,(unsigned char)expected_c);
            return false;
        }
    }

    if ( pos + to_len < orig_len )
    {
        size_t max = strlen(computed) - to_len - pos;
        for ( size_t i = 0 ; i < max ; i++ )
        {
            char computed_c  = computed[ pos + to_len   + i];
            char expected_c  = original[ pos + from_len + i];
            if ( computed_c != expected_c )
            {
                SP_TEST_ERROR("Error checking right bytes (%ld)",i);
                SP_TEST_ERROR("Computed char: %c %02x",computed_c,(unsigned char)computed_c);
                SP_TEST_ERROR("Expected char: %c %02x",expected_c,(unsigned char)expected_c);
                return false;
            }
        }
    }
    
    return true;
}

int main()
{
    char path[ TEST_PATH_LEN] = {0};
    
    bool exists = get_test_file_data(path, TEST_PATH_LEN,RELATIVE_PATH);
    if ( exists == false )
    {
        SP_TEST_ERROR("File %s does not exists.",path);
        return 1;
    }

    sp_csvreader_t reader = {0};
    if ( sp_csvreader_open(&reader,path) == false )
    {
        SP_TEST_ERROR("Could not open file %s.",path);
        return 1;
    }

    while ( sp_csvreader_next(&reader) == true )
    {
        size_t curr = reader.current - 1 ; // already nexted
        if ( reader.records_size < 3 )
        {
            SP_TEST_ERROR("Uncorrect record size found for record %ld.",curr);
            sp_csvreader_close(&reader);
            return 1;
        }
        char *original = string_allocator(reader.records[0]);
        if (  original == NULL )
        {
            SP_TEST_ERROR("string_allocator failed for record %ld.",curr);
            sp_csvreader_close(&reader);
            return 1;
        }

        char *copy = strdup(original);
        if (  copy == NULL )
        {
            SP_TEST_ERROR("string_allocator failed for record %ld.",curr);
            sp_csvreader_close(&reader);
            return 1;
        }

        const char *from = reader.records[1];
        const char   *to = reader.records[2];

        size_t original_len = strlen(original);
        size_t from_len     = strlen(from);
        size_t   to_len     = strlen(to);

        sp_string_t string = spss_create(copy);

        size_t computed_occurencies = spss_replace_all(&string,from,to);
        size_t expected_occurencies = naive_count(original,from);

        if ( computed_occurencies != expected_occurencies )
        {
            SP_TEST_ERROR("computed occurencies(%ld) differs from expected ones(%ld) at iteration %ld.",
                computed_occurencies,expected_occurencies,curr);
            
            sp_csvreader_close(&reader);
            return 1;
        }

        const char *computed = spss_cstr(&string);

        size_t original_i = 0;
        size_t computed_i = 0;
        for ( ; original_i < original_len ; )
        {
            char *ptr  = original + original_i ;
            char *ptr2 = (char *)computed + computed_i ;
            if ( strncmp(ptr,from,from_len) == 0 )
            {
                if ( strncmp(ptr2,to,to_len) == 0 )
                {
                    original_i += from_len;
                    computed_i += to_len;
                    continue;
                }
                else 
                {
                    SP_TEST_ERROR("Iteration %ld: case unmatched.",curr);
                    SP_TEST_ERROR("Expected '%.*s'",(int)to_len,to);
                    SP_TEST_ERROR("Computed '%.*s'",(int)to_len,ptr2);
                    return 1;
                }
            }
            else 
            {
                if ( strncmp(ptr,ptr2,from_len) == 0 )
                {
                    original_i += from_len;
                    computed_i += from_len;
                    continue;
                }
                else 
                {
                    SP_TEST_ERROR("Iteration %ld:",curr);
                    SP_TEST_ERROR("Expected '%.*s'",(int)from_len,ptr);
                    SP_TEST_ERROR("Computed '%.*s'",(int)from_len,ptr2);
                    return 1;
                }
            }
        }

        spss_destroy(&string);
    
        free(original);
        free(copy);
    }

    sp_csvreader_close(&reader);

    SP_TEST_INFO("Test success!");
    return 0;
}