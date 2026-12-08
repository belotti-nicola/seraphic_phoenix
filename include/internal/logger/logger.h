#ifndef SP_LOGGER_H
#define SP_LOGGER_H

typedef enum sp_log_level_t
{
    SP_LOG_DEBUG,
    SP_LOG_INFO,
    SP_LOG_WARN,
    SP_LOG_ERROR,
    SP_LOG_FATAL

} sp_log_level_t;

typedef void (*sp_log_cb)(sp_log_level_t level, const char *msg, void *user_data);

void sp_set_log_callback(sp_log_cb cb, void *user_data);
void sp_log_internal(sp_log_level_t level, const char *fmt, ...);

#endif