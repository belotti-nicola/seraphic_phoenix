#include "string_fun_utility.h"

#include <string.h>
#include "stdint.h"

bool naive_equal(const char *s1, const char *s2)
{
    if ( s1 == NULL || s2 == NULL ) return false;

    size_t s1_len = strlen(s1);
    size_t s2_len = strlen(s2);

    if ( s1_len != s2_len) return false;

    for ( int i = 0 ; i < s1_len ; i++ )
    {
        if ( s1[i] != s2[i] ) return false;
    }

    return true;
}

size_t naive_find_with_len(const char *haystack, size_t haystack_len, const char *needle, size_t needle_len)
{
    if ( needle_len > haystack_len ) return SIZE_MAX;

    for ( size_t i = 0; i + needle_len <= haystack_len; i++ )
        if ( memcmp(haystack + i, needle, needle_len) == 0 ) return i;
    
    return SIZE_MAX;
}

size_t naive_find(const char *haystack, const char *needle)
{
    if ( haystack == NULL || needle == NULL ) return SIZE_MAX;
    
    size_t haystack_len = strlen(haystack);
    size_t needle_len   = strlen(needle);

    return naive_find_with_len(haystack,haystack_len,
                               needle, needle_len);
}

size_t naive_count(const char *src, const char *s)
{
    if ( src == NULL || s == NULL ) return 0;

    size_t s_len = strlen(s);
    
    size_t counter = 0;
    
    char  *curr = (char *)src; 
    
    size_t pos = naive_find(curr,s);
    while ( pos != SIZE_MAX )
    {
        counter++;
        curr += pos + s_len;

        pos = naive_find(curr,s);
    }

    return counter;
}