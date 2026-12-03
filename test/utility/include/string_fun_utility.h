#pragma once

#include <stdbool.h>
#include <stddef.h>

bool   naive_equal(const char *s1, const char *s2);
size_t naive_find_with_len(const char *haystack, size_t haystack_len, const char *needle, size_t needle_len);
size_t naive_find(const char *haystack, const char *needle);
size_t naive_count(const char *src, const char *s);

size_t naive_find_last_index(const char *src, char c);
char  *naive_find_last_ptr(const char *src, char c);

size_t naive_rfind_with_len(const char *haystack, size_t haystack_len, const char *needle, size_t needle_len);
size_t naive_rfind(const char *haystack, const char *needle);