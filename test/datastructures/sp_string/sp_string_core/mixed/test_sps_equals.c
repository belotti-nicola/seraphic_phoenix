#include "test_utils.h"

#include "internal/sp_utils/sp_utils.h"
#include "internal/formats/sp_csvreader.h"
#include "internal/datastructures/sp_string/sp_string_core.h"


#include <stdbool.h>

#define RELATIVE_PATH "/data/test_sps_equals.csv"
#define TEST_PATH_LEN  256
#define STRING_LEN     1024

typedef struct data_t
{
    recipe_t recipe;
    char     string[STRING_LEN];

} data_t;

bool load_test_from_csv(sp_csvreader_t*reader, data_t *test)
{
    if ( reader == NULL || test == NULL)
    {
        SP_TEST_ERROR("Null pointer in function arguments.");
        return false;
    }

    if ( reader->records_size == 0 )
    {
        SP_TEST_ERROR("Error: no entries in the csv.");
        return false;
    }

    size_t recipe_len;

    if ( STRING_TO_SIZE(reader->records[0],NULL,&recipe_len) == false )
    {
        SP_TEST_ERROR("Error: no entries in the csv.");
        return false;
    }

    for ( int i = 0 ; i < recipe_len ; i++)
    {
        int offset = i * 2;

        gen_kind_t tmp_kind;
        int        tmp_int;

        char *int_str      = reader->records[offset];
        char *gen_kind_str = reader->records[offset+1];
        if ( gen_kind_from_string(gen_kind_str,&tmp_kind) == false )
        {
            SP_TEST_ERROR("Error: creating gen_kind data from csv(%s)",gen_kind_str);
            return false;
        }
        if ( STRING_TO_INT(int_str,&tmp_int) == false )
        {
            SP_TEST_ERROR("Error: creating gen_kind size from csv(%s)",int_str);
            return false;
        }
        
        test->recipe.gen_token[i] = tmp_kind;
        test->recipe.gen_size[i]  = tmp_int;
    }

    test->recipe.entries = recipe_len;

    char *tmp = reader->records[recipe_len * 2 + 1];
    strcpy(test->string,tmp);

    return true;
}

bool run_test(data_t data)
{
    recipe_t recipe = data.recipe;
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

    sp_string_t string = spss_create(buffer);

    bool computed = spss_equals_cstr(&string,data.string);
    bool expected = naive_equal(spss_cstr(&string),data.string);
    if ( computed != expected )
    {
        SP_TEST_ERROR("Error: spss_compare_cstr computed res differs from expected.");
        SP_TEST_ERROR("spss_equals_cstr: %s",computed?"true" : "false");
        SP_TEST_ERROR("naive_equal     : %s",expected?"true" : "false");
        free(buffer);
        return false;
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

    data_t test;
    while ( sp_csvreader_next(&reader) == true )
    {
        size_t iteration = reader.current - 1; // already nexted.
        bool res = load_test_from_csv(&reader,&test);
        if ( res == false )
        {
            SP_TEST_ERROR("Error loading test at iteration %ld.",iteration);
            return 1;
        }

        res = run_test(test);
        if ( res == false )
        {
            SP_TEST_ERROR("Error running test at iteration %ld.",iteration);
            return 1;
        }
    }
    
    sp_csvreader_close(&reader);

    return 0;
}