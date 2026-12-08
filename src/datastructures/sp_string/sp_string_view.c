#include "internal/datastructures/sp_string/sp_string_view.h"

#include <string.h>

sp_string_view_t spsv_view(const sp_string_t *s)
{
    sp_string_view_t retVal = {0};
    if ( s == NULL ) return retVal;

    const char *buffer = spss_cstr(s);
    size_t buffer_len  = spss_length(s);

    retVal.ptr = buffer;
    retVal.len = buffer_len;

    return retVal;
}

sp_string_view_t spsv_slice(const sp_string_t *s, size_t start, size_t len)
{
    sp_string_view_t retVal = {0};
    if ( s == NULL ) return retVal;

    const char *buffer = spss_cstr(s);
    size_t buffer_len  = spss_length(s);

    if ( start >= buffer_len ) return retVal;

    if ( start + len > buffer_len ) len = buffer_len - start;

    retVal.ptr = buffer + start;
    retVal.len = len;

    return retVal;
}

sp_string_view_t spsv_view_cstr(const char *c)
{
    sp_string_view_t retVal = {0};
    if ( c == NULL ) return retVal;

    size_t n = strlen(c);

    return spsv_view_ncstr(c,n);
}

sp_string_view_t spsv_view_ncstr(const char *c, size_t n)
{
    sp_string_view_t view = {0};

    if ( c == NULL ) return view;

    view.len = n;
    view.ptr = c;

    return view;
}

bool spsv_view_equals(sp_string_view_t a, sp_string_view_t b)
{
    size_t a_len = a.len;
    size_t b_len = b.len;

    if ( a_len != b_len ) return false;

    const char *a_ptr = a.ptr;
    const char *b_ptr = b.ptr;

    for ( size_t i = 0 ; i < a_len ; i++ )
    {
        if (  a_ptr[ i ] != b_ptr[ i ] )
        {
            return false;
        }
    }

    return true;
}

size_t spsv_view_find(sp_string_view_t haystack, sp_string_view_t needle)
{
    size_t      needle_len = needle.len;
    const char* needle_ptr = needle.ptr; 

    size_t      haystack_len = haystack.len;
    const char *haystack_ptr = haystack.ptr; 

    for ( size_t i = 0 ; i < haystack_len ; i++ )
    {
        if ( i + needle_len > haystack_len) break;

        if ( memcmp( haystack_ptr + i, needle_ptr , needle_len ) == 0 )
        {
            return i;
        }

        i += needle_len;
    }

    return SIZE_MAX;
}

sp_string_t spsv_from_view(sp_string_view_t v)
{
    sp_string_t retVal = {0};
    if ( v.len == 0 ) return retVal;
    
    return spss_ncreate(v.ptr, v.len);
}