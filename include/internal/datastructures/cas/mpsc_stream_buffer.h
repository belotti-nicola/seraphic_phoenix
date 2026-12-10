#ifndef SP_MPSC_STREAMBUFFER
#define SP_MPSC_STREAMBUFFER

#include "internal/datastructures/utility/safe_linear_buffer.h"
#include "internal/datastructures/utility/futex.h"

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdatomic.h>

#include <immintrin.h>
#define CPU_PAUSE() _mm_pause()

//16 BYTE ALIGNMENT TO ENSURE HARDWARE ATOMICITY
typedef struct __attribute__((aligned(16))) sp_mpsc_streambuffer_t
{
    safe_buffer_t *buffer;

    uint64_t  producers_index;
    uint64_t  producers_commit;
    
    uint64_t  consumer_index;

    futex_t   futex_empty;
    futex_t   futex_full;

} sp_mpsc_streambuffer_t;

bool sp_mpsc_sb_init(sp_mpsc_streambuffer_t *mpsc_sb, safe_buffer_t *safe_buffer);

bool sp_mpsc_sb_push(
    sp_mpsc_streambuffer_t *sb,
    uint8_t *buff,
    size_t buff_size);

bool sp_mpsc_sb_pop(
    sp_mpsc_streambuffer_t *sb,
    uint8_t *buff,
    size_t buff_size);

bool sp_mpsc_sb_peek(sp_mpsc_streambuffer_t *sb, uint8_t *buff, size_t buff_size);
bool sp_mpsc_sb_advance(sp_mpsc_streambuffer_t *sb, size_t buff_size);




#endif