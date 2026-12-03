#ifndef SP_UTILS_H
#define SP_UTILS_H

#include <stdio.h>

#define SP_TRACE_MSG(fmt, ...) \
    printf(fmt "\n", ##__VA_ARGS__)

#endif // SP_UTILS_H

