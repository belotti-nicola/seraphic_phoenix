#include "internal/datastructures/sp_string/sp_string_core.h"
#include "internal/formats/sp_csvreader.h"
#include "internal/sp_utils/sp_utils.h"

#include "test_utils.h"

#include <string.h>
#include <stdbool.h>

#define RELATIVE_PATH  "/data/test_sps_contains.csv"
#define TEST_PATH_LEN  256

#define EXPECTED_RECORDS_SIZE 2

int main()
{
    char path[ TEST_PATH_LEN] = {0};
    
    bool exists = get_test_file_data( path, TEST_PATH_LEN , RELATIVE_PATH );
    if ( exists == false )
    {
        SP_TEST_ERROR("File %s does not exists.",path);
        return 1;
    }

    sp_csvreader_t reader = {0};
    if ( sp_csvreader_open(&reader,path) == false )
    {
        SP_TEST_ERROR("Could not open file %s.",path);
        sp_csvreader_close(&reader);
        return 1;
    }

    while ( sp_csvreader_next(&reader) != false )
    {
        size_t iteration = reader.current - 1; // already nexted.

        size_t records_size = reader.records_size;
        if (   records_size != EXPECTED_RECORDS_SIZE )
        {
            SP_TEST_ERROR("Error at records %ld: unexpected records size (%ld instead of %d).",
                iteration,records_size,EXPECTED_RECORDS_SIZE );
            sp_csvreader_close(&reader);
            return 1;
        }

        char *pattern = reader.records[0];
        char *buffer  = string_allocator(pattern);
        if (  buffer == NULL )
        {
            SP_TEST_ERROR("string_allocator failed for pattern %s.",pattern);
            sp_csvreader_close(&reader);
            return 1;
        }

        char *match = reader.records[1];
        if (  match == NULL )
        {
            SP_TEST_ERROR("From string is null.");
            sp_csvreader_close(&reader);
            free(buffer);
            return 1;
        }

        sp_string_t string = spss_create(buffer);
    
        bool computed = spss_contains(&string,match);
        bool expected = ( naive_find( buffer,match) < SIZE_MAX ) ;

        if ( computed != expected )
        {
            SP_TEST_ERROR("Test check failed at iteration %ld.",iteration);
            SP_TEST_ERROR("Computed %s.",computed ? "true" : "false" );
            SP_TEST_ERROR("Expected %s.",expected ? "true" : "false" );
            sp_csvreader_close(&reader);
            free(buffer);
            return 1;
        }

        free(buffer);
    }
    
    sp_csvreader_close(&reader);
    
    return 0;
}