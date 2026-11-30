#pragma once

#include "string_builder.h"
#include "string_gen.h"
#include "string_builder.h"
#include "string_gen_utility.h"
#include "string_fun_utility.h"
#include "string_allocator.h"

#include "sp_utils.h"


#include "test_cases.h"

#include "test_files.h"

#include <stdlib.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <libgen.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include <limits.h>

#define SP_TEST_INFO(fmt, ...) \
    SP_TRACE_MSG("[TEST INFO] %s:%d: " fmt, __FILE__,__LINE__, ##__VA_ARGS__) \

#define SP_TEST_ERROR(fmt, ...) \
    SP_TRACE_MSG("[TEST ERROR] %s:%d: " fmt, __FILE__,__LINE__, ##__VA_ARGS__) \

#define PATH_LEN 1024

#define file_exists(filepath)                         file_exists_impl(filepath)
#define test_file_exists(out)                         test_file_exists_impl(out)
#define compute_test_file_name(out, size)             compute_test_file_name_impl(out, size, __FILE__)
#define compute_test_current_dir(out,size)            compute_test_current_dir(out,size)
#define files_counter(path)                           files_counter_impl(path, __FILE__)
#define sleep_ms(value_ms)                            sleep_ms_impl(value_ms)
#define count_rows_across_files(dir_path,prefix)      count_rows_across_files_impl(dir_path,prefix)
#define count_rows(filename)                          count_rows_impl(filename)
#define STRING_TO_INT(s,val)                          STRING_TO_INT_impl(s,val)  
#define STRING_TO_UINT64(s,val)                       STRING_TO_UINT64_impl(s,val)  
#define STRING_TO_BOOL(s,val)                         STRING_TO_BOOL_impl(s,val)  
#define STRING_TO_SIZE(s,ptr,val)                     STRING_TO_SIZE_impl(s,ptr,val)  

bool file_exists_impl(const char *path);
char *get_executable_directory(char *out, size_t out_size);
char *compute_test_file_name_impl(char *out, size_t out_size, const char *calling_file);
int files_counter_impl(const char* path, const char *calling_file);
int compute_test_current_dir_impl(char* out, size_t out_size);
void sleep_ms_impl(int value_ms);
long count_rows_impl(const char *filename);
long count_rows_across_files_impl(const char *dir_path, const char *prefix);
bool STRING_TO_INT_impl(char *s, int *value);
bool STRING_TO_UINT64_impl(char *s, uint64_t *value);
bool STRING_TO_BOOL_impl(char *s, bool *value);
bool STRING_TO_SIZE_impl(char *s, char **ptr, size_t *value);