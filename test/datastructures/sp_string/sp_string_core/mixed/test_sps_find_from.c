#include "internal/datastructures/sp_string/sp_string_core.h"
#include "internal/formats/sp_csvreader.h"
#include "internal/sp_utils/sp_utils.h"

#include "test_utils.h"

#include <string.h>
#include <stdbool.h>

#define RELATIVE_PATH  "/data/test_sps_find_from.csv"
#define TEST_PATH_LEN  256
#define NEEDLE_LEN     100

#define EXPECTED_RECORDS_SIZE 3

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
        return 1;
    }

    bool res;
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
            free(buffer);
            sp_csvreader_close(&reader);
            return 1;
        }

        char *pos_str = reader.records[2];
        if (  pos_str == NULL )
        {
            SP_TEST_ERROR("Pos string is null.");
            free(buffer);
            sp_csvreader_close(&reader);
            return 1;
        }
        size_t pos = 0;
        if ( STRING_TO_SIZE(pos_str,NULL,&pos) == false )
        {
            SP_TEST_ERROR("Pos string conversion failed (%s).",pos_str);
            free(buffer);
            sp_csvreader_close(&reader);
            return 1;
        }

        sp_string_t string = spss_create(buffer);
    
        size_t computed = spss_find_from(&string,match,pos);

        char *offset_buffer = buffer + pos;
        size_t expected = naive_find(offset_buffer,match);

        if ( computed != expected )
        {
            SP_TEST_ERROR("Test check failed at iteration %ld.",iteration);
            SP_TEST_ERROR("Computed %ld.",computed);
            SP_TEST_ERROR("Expected %ld.",expected);
            free(buffer);
            sp_csvreader_close(&reader);
            return 1;
        }

        free(buffer);
    }
    
    sp_csvreader_close(&reader);
    
    return 0;
}