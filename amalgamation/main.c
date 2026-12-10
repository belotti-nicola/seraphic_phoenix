#include "seraphic_phoenix_am.h"
#include <stdio.h>

//      logging system
#define GENERIC_TRACE(fmt, ...) \
    fprintf(stdout, fmt "\n", ##__VA_ARGS__)

//      main.c logging	
#define TRACE(fmt, ...) \
    GENERIC_TRACE("[APP] " fmt, ##__VA_ARGS__)


void logger_fun(sp_log_level_t level, const char *msg, void *user_data)
{
    (void)user_data;
	
	/*
	super lazy toString function
	*/
    const char *level_str = (level == SP_LOG_ERROR) ? "ERROR" : "INFO"; 
    
    GENERIC_TRACE("[seraphic_phoenix - %s] %s", level_str, msg);
}

int main(void)
{
    sp_set_log_callback(logger_fun, NULL);

    uint8_t buffer[256] = {0};
    ring_buffer rb;
    sp_rb_setup(&rb, buffer, 256);

    TRACE("Amalgamation version %s", sp_version());

    sp_mpsc_streambuffer_t sbuf;

    futex_t futex;

    return 0;
}