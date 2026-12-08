#include "internal/datastructures/sp_string/sp_string_core.h"

#include "test_utils.h"

#include <string.h>
#include <stdbool.h>

#define MAX_TESTS 100

size_t test_compute_size_check(size_t size, size_t pos, size_t len)
{
    if ( pos == 0 && size < len ) return 0;

    if ( pos + len > size ) return pos;

    return size - len;
}

typedef struct nerase_data_t
{
    size_t  pos;
    size_t  len;
    bool    exit_code;

    char *buf_recipe;

} nerase_data_t;

int main()
{
    nerase_data_t nerase_data_test[] ={ 
        { 
            .pos = 2, .len = 5, .exit_code = true,
            .buf_recipe = "GEN_ALPHA33GEN_DIGITS33"
        },
        { 
            .pos = 11, .len = 8, .exit_code = true,
            .buf_recipe = "GEN_COUNTER11GEN_SAME2GEN_DIGITS3GEN_SAME2"
        },
        { 
            .pos = 0, .len = 2, .exit_code = true,
            .buf_recipe = "GEN_CASE_MIX5GEN_SAME5GEN_DIGITS1GEN_SAME10"
        }
    };

    size_t test_number = sizeof(nerase_data_test) / sizeof(nerase_data_t);
    for ( size_t i = 0 ; i < test_number ; i++ )
    {
        nerase_data_t current = nerase_data_test[i];

        size_t pos   = current.pos;
        size_t len   = current.len;
        char *recipe = current.buf_recipe;

        char *buffer = string_allocator(recipe);
        if (  buffer == NULL )
        {
            SP_TEST_ERROR("String allocator failed at iteration %ld.",i);
            return 1;
        }

        sp_string_t string = spss_create(buffer);
        sp_string_t cloned = spss_clone(&string);

        size_t old_size = spss_length(&string);

        if ( spss_erase(&string,pos,len) == false )
        {
            SP_TEST_ERROR("spss_erase failed");
            return 1;
        }

        size_t computed_size = spss_length(&string);
        size_t expected_size = test_compute_size_check(old_size,pos,len);
        if ( computed_size != expected_size )
        {
            SP_TEST_ERROR("Error at iteration %ld :: spss_erase :: length check fail.",i);
            SP_TEST_ERROR("Computed %zu",computed_size);
            SP_TEST_ERROR("Expected %zu",expected_size);
            return 1;
        }

        size_t before_bytes = 0;
        if ( pos > 0 ) before_bytes = pos;
        else           before_bytes = 0;

        for ( size_t before_pos_i = 0 ; before_pos_i < before_bytes ; before_pos_i++ )
        {
            char computed = spss_at( &string, before_pos_i);
            char expected = spss_at( &cloned, before_pos_i);

            if ( computed != expected )
            {
                SP_TEST_ERROR("Error for test sample %ld",i);
                SP_TEST_ERROR("Checking %ld-th char (before pos)",before_pos_i);
                SP_TEST_ERROR("Computed: %c (%02X)",computed,(unsigned char)computed);
                SP_TEST_ERROR("Expected: %c (%02X)",expected,(unsigned char)expected);
                SP_TEST_ERROR("len: %ld",len);
                SP_TEST_ERROR("pos: %ld",pos);
                SP_TEST_ERROR("string computed: %s",spss_cstr(&string));
                SP_TEST_ERROR("string expected: %s",spss_cstr(&cloned));
                return 1;
            }
        }

        size_t after_bytes = 0; // care: underflow 
        if ( pos <=computed_size && len <=computed_size - pos) after_bytes =computed_size - pos - len;
        else                                           after_bytes = 0;

        for ( size_t after_pos_i = 0 ; after_pos_i < after_bytes ; after_pos_i++ )
        {
            char computed = spss_at( &string, pos + after_pos_i      );
            char expected = spss_at( &cloned, pos + after_pos_i + len);

            if ( computed != expected )
            {
                SP_TEST_ERROR("Error for test sample %ld",i);
                SP_TEST_ERROR("Checking char %ld after pos",after_pos_i);
                SP_TEST_ERROR("Computed: %c",computed);
                SP_TEST_ERROR("Expected: %c",expected);
                SP_TEST_ERROR("len: %ld",len);
                SP_TEST_ERROR("pos: %ld",pos);
                SP_TEST_ERROR("string computed: %s",spss_cstr(&string));
                SP_TEST_ERROR("string expected: %s",spss_cstr(&cloned));
                return 1;
            }
        }

        spss_destroy(&string);
        spss_destroy(&cloned);


        free(buffer);
    }

    SP_TEST_INFO("Test success");
    return 0;

}