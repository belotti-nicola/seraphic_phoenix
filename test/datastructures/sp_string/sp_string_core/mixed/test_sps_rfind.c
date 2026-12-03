#include "internal/datastructures/sp_string/sp_string_core.h"
#include "internal/formats/sp_csvreader.h"
#include "internal/sp_utils/sp_utils.h"

#include "test_utils.h"

#include <string.h>
#include <stdbool.h>

#define TEST_PATH_LEN  512
#define NEEDLE_LEN     100

#define EXPECTED_RECORDS_SIZE 2

int main()
{
    char path[ TEST_PATH_LEN] = {0};
    
    bool exists = GET_SP_TEST_FILE(path, TEST_PATH_LEN);
    if ( exists == false )
    {
        SP_TEST_ERROR("Test file does not exist");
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
        size_t iteration = reader.current - 1; // already nexted.

        size_t entries  = reader.records_size;
        if (   entries != EXPECTED_RECORDS_SIZE )
        {
            SP_TEST_ERROR("csv record entries(%ld) differs from expected (%d).",entries,EXPECTED_RECORDS_SIZE);
            sp_csvreader_close(&reader);
            return 1;
        }

        char *recipe_str = reader.records[0];
        if ( recipe_str == NULL )
        {
            SP_TEST_ERROR("Recipe_str is null.");
            sp_csvreader_close(&reader);
            return 1;
        }
        char *needle = reader.records[1];
        if ( needle == NULL )
        {
            SP_TEST_ERROR("Needle is null.");
            sp_csvreader_close(&reader);
            return 1;
        }

        char *original = string_allocator(recipe_str);
        if (  original == NULL )
        {
            SP_TEST_ERROR("string_allocator error.");
            sp_csvreader_close(&reader);
            return 1;
        }
        char *copy = strdup(original);
        if (  copy == NULL )
        {
            SP_TEST_ERROR("string_allocator error.");
            sp_csvreader_close(&reader);
            free(original);
            free(copy);
            return 1;
        }

        sp_string_t string = spss_create(copy);

        size_t computed = spss_rfind(&string,needle);
        size_t expected = naive_rfind(original,needle);
        if (   computed != expected )
        {
            SP_TEST_ERROR("spss_rfind error.");
            SP_TEST_ERROR("Computed %ld",computed);
            SP_TEST_ERROR("Expected %ld",expected);
            sp_csvreader_close(&reader);
            free(original);
            free(copy);
            return 1;
        }     

        SP_TEST_INFO("Test run at iteration %ld success.",iteration);

        free(original);
        free(copy);
    }
    
    sp_csvreader_close(&reader);
    
    return 0;
}