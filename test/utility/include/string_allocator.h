#pragma once

#include <stddef.h>

char *string_nallocator(const char *pattern, size_t pattern_size);
char *string_allocator(const char *pattern);