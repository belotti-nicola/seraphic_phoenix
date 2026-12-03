#include "test_utils.h"

#include "string_allocator.h"

#include "internal/sp_utils/sp_utils.h"
#include "internal/formats/sp_csvreader.h"
#include "internal/datastructures/sp_string/sp_string_core.h"

#include "seraphic_phoenix.h"


#include <stdbool.h>

#define RELATIVE_PATH "/data/test_sps_replace.csv"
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
        for ( int i = 0 ; i < pos ; i++ )
        {
            char computed_c  = computed[ i ];
            char expected_c  = original[ i ];
            if ( computed_c != expected_c )
            {
                SP_TEST_ERROR("Error checking left bytes (%d)",i);
                SP_TEST_ERROR("Computed char: %c %02x",computed_c,(unsigned char)computed_c);
                SP_TEST_ERROR("Expected char: %c %02x",expected_c,(unsigned char)expected_c);
                return false;
            }
        }
    }

    for ( int i = 0 ; i < to_len ; i++ )
    {
        char computed_c  = computed[ i + pos ];
        char expected_c  = to[ i ];
        if ( computed_c != expected_c )
        {
            SP_TEST_ERROR("Error checking replaced bytes (%d)",i);
            SP_TEST_ERROR("Computed char: %c %02x",computed_c,(unsigned char)computed_c);
            SP_TEST_ERROR("Expected char: %c %02x",expected_c,(unsigned char)expected_c);
            return false;
        }
    }

    if ( pos + to_len < orig_len )
    {
        size_t max = strlen(computed) - to_len - pos;
        for ( int i = 0 ; i < max ; i++ )
        {
            char computed_c  = computed[ pos + to_len   + i];
            char expected_c  = original[ pos + from_len + i];
            if ( computed_c != expected_c )
            {
                SP_TEST_ERROR("Error checking right bytes (%d)",i);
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
        char *ptr = string_allocator(reader.records[0]);
        if ( ptr == NULL )
        {
            SP_TEST_ERROR("string_allocator failed for record %ld.",curr);
            sp_csvreader_close(&reader);
            return 1;
        }
        char *original = strdup(ptr);
        if ( original == NULL )
        {
            SP_TEST_ERROR("strdup original failed for record %ld.",curr);
            sp_csvreader_close(&reader);
            return 1;
        }


        const char *from = reader.records[1];
        const char   *to = reader.records[2];

        sp_string_t string = spss_create(ptr);

        bool computed = spss_replace(&string,from,to);
        bool expected = ( naive_find(original,from) != SIZE_MAX );

        if ( computed != expected )
        {
            SP_TEST_ERROR("Computed spss_replace differs from expected one for record %ld.",curr);
            SP_TEST_ERROR("Computed: %s.",computed ? "true" : false);
            SP_TEST_ERROR("Expected: %s.",expected ? "true" : false);
            return 1;
        }

        if ( expected == true && check_replace_done( original,spss_cstr(&string),from,to ) == false)
        {
            SP_TEST_ERROR("Computed spss_replace error for record %ld.",curr);
            SP_TEST_ERROR("Computed: %s.",computed ? "true" : false);
            SP_TEST_ERROR("Expected: %s.",expected ? "true" : false);
            return 1;
        }
        else 
        {

        }

        free(ptr);
        free(original);
    }

    sp_csvreader_close(&reader);

    SP_TEST_INFO("Test success!");
    return 0;
}