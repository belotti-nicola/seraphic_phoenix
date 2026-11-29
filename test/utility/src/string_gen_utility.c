#include "string_gen_utility.h"
#include <string.h>

const char *gen_kind_to_string(gen_kind_t gen_kind)
{
    switch(gen_kind)
    {
        case GEN_SAME: return "GEN_SAME";
        case GEN_ALPHA: return "GEN_ALPHA";
        case GEN_DIGITS: return "GEN_DIGITS";
        case GEN_COUNTER: return "GEN_COUNTER";
        case GEN_BYTES: return "GEN_BYTES";
        case GEN_RANDOM: return "GEN_RANDOM";
        case GEN_CASE_MIX: return "GEN_CASE_MIX";
        case GEN_SPACES: return "GEN_SPACES";
        default: return "UNKNOWN";
    }
}

bool gen_kind_from_string(const char * gen_kind, gen_kind_t *out)
{
    if( strcmp(gen_kind,"GEN_SAME")     == 0 ) { *out = GEN_SAME;      return true; }
    if( strcmp(gen_kind,"GEN_ALPHA")    == 0 ) { *out = GEN_ALPHA;     return true; }
    if( strcmp(gen_kind,"GEN_DIGITS")   == 0 ) { *out = GEN_DIGITS;    return true; }
    if( strcmp(gen_kind,"GEN_COUNTER")  == 0 ) { *out = GEN_COUNTER;   return true; }
    if( strcmp(gen_kind,"GEN_BYTES")    == 0 ) { *out = GEN_BYTES;     return true; }
    if( strcmp(gen_kind,"GEN_RANDOM")   == 0 ) { *out = GEN_RANDOM;    return true; }
    if( strcmp(gen_kind,"GEN_CASE_MIX") == 0 ) { *out = GEN_CASE_MIX;  return true; }
    if( strcmp(gen_kind,"GEN_SPACES")   == 0 ) { *out = GEN_SPACES;    return true; }

    return false;
}