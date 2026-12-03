#include "internal/datastructures/sp_string/sp_string_core.h"
#include "internal/formats/sp_csvreader.h"
#include "internal/sp_utils/sp_utils.h"

#include "test_utils.h"

#include <string.h>
#include <stdbool.h>

#define RELATIVE_PATH  "/data/test_sps_find.csv"
#define  TEST_PATH_LEN 256
#define NEEDLE_LEN     100

typedef struct find_test_data_t
{
    recipe_t recipe;
    char     needle[100];

} find_test_data_t;

bool load_test_case_from_csv(sp_csvreader_t*reader, find_test_data_t *test)
{
    if ( reader == NULL || test == NULL ) return false;

    size_t entries = reader->records_size;
    if ( entries == 0)
    {
        SP_TEST_ERROR("csv record is empty. skipping");
        return false;
    }

    bool parse;
    recipe_t recipe = {0};
    size_t rec_size; 

    char *rec_num_str = reader->records[0];
    parse = STRING_TO_SIZE(rec_num_str,NULL,&rec_size);
    if ( parse == false ) 
    {
        SP_TEST_ERROR("Error: string conversion to int (%s)",rec_num_str);
        return false;               
    }
    size_t expected_entries = rec_size * 2 + 2;
    if ( reader->records_size != expected_entries )
    {
        SP_TEST_ERROR("csv record error: entries(%ld) does not match with expected ones(%ld)",reader->records_size,expected_entries);
        return false;
    }
    recipe.entries = rec_size;
        
    for ( int i = 0; i < rec_size * 2 ; i++)
    {
        size_t curr  = i + 1;
        size_t index = i/2;
        char *tmp = reader->records[curr];
        if ( curr % 2 == 0 )
        {
            size_t size;
            parse = STRING_TO_SIZE(tmp,NULL,&size);
            if ( parse == false ) 
            {
                SP_TEST_ERROR("Error: string conversion to int (%s)",tmp);
                return false;
            }
            recipe.gen_size[index] = size;
        }
        else
        {
            gen_kind_t kind;
            parse = gen_kind_from_string(tmp,&kind);
            if ( parse == false )
            {
                SP_TEST_ERROR("Error: string conversion to gen_kind_ (%s)",tmp);
                return false;
            }
            recipe.gen_token[index] = kind;
        }
    }

    strcpy(test->needle,reader->records[rec_size * 2 + 1]);
    test->recipe = recipe;

    return true;
}

bool run_test_case(find_test_data_t *test)
{
    if ( test == NULL ) return false;

    recipe_t recipe = test->recipe;
    size_t buffer_size = string_recipe_expected_size(&recipe) + 1;

    char *buffer = (char *)malloc( buffer_size );
    if (  buffer == NULL )
    {
        SP_TEST_ERROR("Malloc failed.");
        return false;
    }

    string_builder_t builder = {0};
    
    if ( string_builder_init(&builder,buffer,buffer_size) == false )
    {
        SP_TEST_ERROR("Builder failed.");
        free(buffer);
        return false;
    }

    if ( string_builder_recipe(&builder,&recipe) == false )
    {
        SP_TEST_ERROR("Building string from recipe failed.");
        free(buffer);
        return false;
    }

    char *needle = test->needle;

    sp_string_t string = spss_create(buffer);
        
    size_t    computed = spss_find(&string,needle);
    size_t    expected = naive_find(buffer,needle);
    
    if ( computed != expected )
    {
        SP_TEST_ERROR("Error: spss_find computed res differs from expected.");
        SP_TEST_ERROR("computed: %ld",computed);
        SP_TEST_ERROR("expected: %ld",expected);
        free(buffer);
        return 1;
    }

    free(buffer);
    spss_destroy(&string);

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

    bool res;
    find_test_data_t test_data = {0};
    while ( sp_csvreader_next(&reader) != false )
    {
        size_t iteration = reader.current - 1; // already nexted.
        res = load_test_case_from_csv(&reader,&test_data);
        if ( res == false )
        {
            SP_TEST_ERROR("Error loading test number %ld.",iteration);
            return 1;
        }

        res = run_test_case(&test_data);
        if ( res == false )
        {
            SP_TEST_ERROR("Error running test number %ld.",iteration);
            return 1;
        }

    }
    
    sp_csvreader_close(&reader);
    
    return 0;
}