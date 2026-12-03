#include "internal/datastructures/sp_string/sp_string_core.h"
#include "internal/formats/sp_csvreader.h"
#include "internal/sp_utils/sp_utils.h"

#include "test_utils.h"

#include <string.h>
#include <stdbool.h>

#define RELATIVE_PATH  "/data/test_sps_start_with.csv"
#define  TEST_PATH_LEN 256

#define EXPECTED_RECORDS_SIZE 2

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

    while ( sp_csvreader_next(&reader) != false )
    {
        size_t iteration = reader.current - 1; // already nexted

        size_t entries  = reader.records_size;
        if (   entries != EXPECTED_RECORDS_SIZE )
        {
            SP_TEST_ERROR("csv record entries(%ld) differs from expected (%d).",entries,EXPECTED_RECORDS_SIZE);
            sp_csvreader_close(&reader);
            return false;
        }

        char *recipe_str = reader.records[0];
        if ( recipe_str == NULL )
        {
            SP_TEST_ERROR("Recipe_str is null.");
            sp_csvreader_close(&reader);
            return false;
        }
        char *suffix = reader.records[1];
        if (  suffix == NULL )
        {
            SP_TEST_ERROR("Suffix is null.");
            sp_csvreader_close(&reader);
            return false;
        }

        char *original = string_allocator(recipe_str);
        if (  original == NULL )
        {
            SP_TEST_ERROR("string_allocator error.");
            sp_csvreader_close(&reader);
            return false;
        }
        char *copy = strdup(original);
        if (  copy == NULL )
        {
            SP_TEST_ERROR("string_allocator error.");
            sp_csvreader_close(&reader);
            free(original);
            return false;
        }

        sp_string_t string = spss_create(copy);

        bool computed = spss_ends_with(&string,suffix);

        char *original_offset = original + strlen(original) - strlen(suffix);
        bool expected = ( naive_find(original,suffix) == 0 );
        if (  computed != expected )
        {
            SP_TEST_ERROR("spss_starts_with error.");
            SP_TEST_ERROR("Computed %s",computed?"true":"false");
            SP_TEST_ERROR("Expected %s",expected?"true":"false");
            sp_csvreader_close(&reader);
            free(original);
            free(copy);
            return false;
        }

        SP_TEST_INFO("Test run at iteration %ld success.",iteration);

        free(original);
        free(copy);
    }
    
    sp_csvreader_close(&reader);
    
    return 0;
}