#ifndef SP_VERSION_H
#define SP_VERSION_H

#define SP_VERSION_MAJOR  1
#define SP_VERSION_MINOR  0
#define SP_VERSION_PATCH  0
#define SP_VERSION_STRING "1.0.0"

#define SP_VERSION_NUMBER \
    (SP_VERSION_MAJOR * 10000 + SP_VERSION_MINOR * 100 + SP_VERSION_PATCH)

const char *sp_version(void);

#endif