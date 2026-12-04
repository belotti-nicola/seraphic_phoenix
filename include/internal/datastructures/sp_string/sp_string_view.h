#ifndef SP_STRING_VIEW_H
#define SP_STRING_VIEW_H

#include "sp_string_core.h"

typedef struct sp_string_view_t
{
    const char *ptr;
    size_t      len;

} sp_string_view_t;

sp_string_view_t spsv_view(const sp_string_t *s);
sp_string_view_t spsv_slice(const sp_string_t *s, size_t start, size_t len);
sp_string_view_t spsv_view_cstr(const char *c);
sp_string_view_t spsv_view_ncstr(const char *c, size_t n);
bool             spsv_view_equals(sp_string_view_t a, sp_string_view_t b);
size_t           spsv_view_find(sp_string_view_t haystack, sp_string_view_t needle);
sp_string_t      spsv_from_view(sp_string_view_t v);

#endif