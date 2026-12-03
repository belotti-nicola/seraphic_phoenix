#pragma once

#include <stddef.h>
#include <stdbool.h>

#define GET_SP_TEST_FILE(out,size) get_sp_test_file(out,size,__FILE__)

bool get_test_directory(char *out, size_t out_size);
bool get_test_file_data(char *out, size_t out_size, char *relative_path);
bool get_sp_test_file(char *out, size_t out_size, char *filename);
bool file_exists(const char *path);
