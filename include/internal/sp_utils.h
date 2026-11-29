#ifndef SP_UTILS_H
#define SP_UTILS_H

#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

#define TEST_ERROR(fmt, ...) \
    printf("[TEST ERROR] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)

#define TEST_INFO(fmt, ...) \
    printf("[TEST INFO] " fmt "\n", ##__VA_ARGS__)

#define TRACE_ERROR_POSITION() \
    printf("Error at %s:%d\n",__FILE__,__LINE__)

#endif // SP_UTILS_H

