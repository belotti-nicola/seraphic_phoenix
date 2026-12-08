#include "internal/logger/logger.h"

#include <stdarg.h>
#include <stdio.h>

#define LOG_BUFFER_SIZE 512

static sp_log_cb    g_log_cb = NULL;
static void *g_log_user_data = NULL;

void sp_set_log_callback(sp_log_cb cb, void *user_data)
{
    g_log_cb        = cb;
    g_log_user_data = user_data;
}

void sp_log_internal(sp_log_level_t level, const char *fmt, ...)
{   
    if ( g_log_cb == NULL ) return;
    
    char buffer[LOG_BUFFER_SIZE];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    g_log_cb(level, buffer, g_log_user_data);
}