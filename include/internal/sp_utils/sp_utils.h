#ifndef SP_UTILS_H
#define SP_UTILS_H

#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>


#define SP_TRACE_MSG(fmt, ...) \
    printf(fmt "\n", ##__VA_ARGS__)

#endif // SP_UTILS_H

