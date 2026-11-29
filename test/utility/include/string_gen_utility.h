#include "string_common_defs.h"

#include <stdbool.h>

const char *gen_kind_to_string(gen_kind_t gen_kind);
bool gen_kind_from_string(const char * gen_kind, gen_kind_t *out);