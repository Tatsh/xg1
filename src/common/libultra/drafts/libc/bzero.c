#include "common/libultra/include/memory.h"

#define BZERO_WORD_BYTES ((s32)sizeof(u32))
#define BZERO_BLOCK_BYTES (8 * BZERO_WORD_BYTES)
#define BZERO_ALIGNMENT_MASK (BZERO_WORD_BYTES - 1)

void bzero(void *memory, s32 size) {
    u8 *bytes = memory;
    u32 *words;

    if (size <= 0) {
        return;
    }
    if (size >= 12) {
        while (((size_t)bytes & BZERO_ALIGNMENT_MASK) != 0) {
            *bytes++ = 0;
            size--;
        }
        words = (u32 *)bytes;
        while (size >= BZERO_BLOCK_BYTES) {
            words[0] = 0;
            words[1] = 0;
            words[2] = 0;
            words[3] = 0;
            words[4] = 0;
            words[5] = 0;
            words[6] = 0;
            words[7] = 0;
            words += 8;
            size -= BZERO_BLOCK_BYTES;
        }
        while (size >= BZERO_WORD_BYTES) {
            *words++ = 0;
            size -= BZERO_WORD_BYTES;
        }
        bytes = (u8 *)words;
    }
    while (size-- > 0) {
        *bytes++ = 0;
    }
}
