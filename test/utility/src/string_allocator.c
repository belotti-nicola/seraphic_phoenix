#include <string_allocator.h>

#include "sp_utils.h"

#define GEN_SAME_TOKEN     "GEN_SAME"
#define GEN_ALPHA_TOKEN    "GEN_ALPHA"
#define GEN_DIGITS_TOKEN   "GEN_DIGITS"
#define GEN_COUNTER_TOKEN  "GEN_COUNTER"
#define GEN_BYTES_TOKEN    "GEN_BYTES"
#define GEN_RANDOM_TOKEN   "GEN_RANDOM"
#define GEN_CASE_MIX_TOKEN "GEN_CASE_MIX"
#define GEN_SPACES_TOKEN   "GEN_SPACES"

#define  MAX_RECIPE_LEN 20

#include "string_gen.h"
#include "test_utils.h"

#include <stdbool.h>

char *string_nallocator(const char *pattern, size_t pattern_size)
{
    if ( pattern == NULL || pattern_size == 0) return NULL;

    recipe_t recipe[ MAX_RECIPE_LEN] = {0};
    
    int  token = 0;
    bool token_parsing = true; 
    for( int i = 0 ; i < pattern_size ;  )
    {
        const char *curr =  pattern + i;
        if ( token >=  MAX_RECIPE_LEN ) break;

        if ( token_parsing )
        {
            if ( strncmp( curr, GEN_SAME_TOKEN,strlen(GEN_SAME_TOKEN) ) == 0 )
            {
                i += strlen(GEN_SAME_TOKEN);
                recipe->gen_token[token] = GEN_SAME;
                token_parsing = false;
                continue;
            }
            if ( strncmp( curr, GEN_ALPHA_TOKEN, strlen(GEN_ALPHA_TOKEN) ) == 0 )
            {
                i += strlen(GEN_ALPHA_TOKEN);
                recipe->gen_token[token] = GEN_ALPHA;
                token_parsing = false;
                continue;
            }
            if ( strncmp( curr, GEN_DIGITS_TOKEN,strlen(GEN_DIGITS_TOKEN) ) == 0 )
            {
                i += strlen(GEN_DIGITS_TOKEN);
                recipe->gen_token[token] = GEN_DIGITS;
                token_parsing = false;
                continue;
            }
            if ( strncmp( curr, GEN_COUNTER_TOKEN, strlen(GEN_COUNTER_TOKEN)) == 0 )
            {
                i += strlen(GEN_COUNTER_TOKEN);
                recipe->gen_token[token] = GEN_COUNTER;
                token_parsing = false;
                continue;
            }
            if ( strncmp( curr, GEN_BYTES_TOKEN, strlen(GEN_BYTES_TOKEN)) == 0 )
            {
                i += strlen(GEN_BYTES_TOKEN);
                recipe->gen_token[token] = GEN_BYTES;
                token_parsing = false;
                continue;
            }
            if ( strncmp( curr, GEN_RANDOM_TOKEN, strlen(GEN_RANDOM_TOKEN)) == 0 )
            {
                i += strlen(GEN_RANDOM_TOKEN);
                recipe->gen_token[token] = GEN_RANDOM;
                token_parsing = false;
                continue;
            }
            if ( strncmp( curr, GEN_CASE_MIX_TOKEN, strlen(GEN_CASE_MIX_TOKEN)) == 0 )
            {
                i += strlen(GEN_CASE_MIX_TOKEN);
                recipe->gen_token[token] = GEN_CASE_MIX;
                token_parsing = false;
                continue;
            }
            if ( strncmp( curr, GEN_SPACES_TOKEN, strlen(GEN_SPACES_TOKEN)) == 0 )
            {
                i += strlen(GEN_SPACES_TOKEN);
                recipe->gen_token[token] = GEN_SPACES;
                token_parsing = false;
                continue;
            }

            return NULL;
        } 
        else 
        {
            char *hit;
            size_t token_size;
            if ( STRING_TO_SIZE( (char *)curr ,&hit,&token_size ) == false )
            {
                return NULL;
            }
            recipe->gen_size[token] = token_size;
            recipe->entries         = token;
            i += (int)(hit - curr);
            token++;
            token_parsing = true;
        }
    }

    if ( token == 0 )
    {
        return NULL;
    }

    recipe->entries = token;

    size_t expected_size = string_recipe_expected_size(recipe) + 1; 
    if ( expected_size == 0 )
    {
        return NULL;
    }

    char *ptr = (char *)malloc(expected_size);
    if ( ptr == NULL )
    {
        return NULL;
    }

    string_builder_t builder = {0};

    if ( string_builder_init(&builder,ptr,expected_size) == false )
    {
        free(ptr);
        return NULL;
    }

    if ( string_builder_recipe(&builder,recipe) == false )
    {
        free(ptr);
        return NULL;
    }

    return ptr;

}

char *string_allocator(const char *pattern)
{
    size_t len = strlen(pattern);
    return string_nallocator(pattern,len);
}