#include "memfill.h"

/* The ROM has separate byte-fill entries with identical loops. */
void FillMemoryWithByte_8005DC08(u8 *destination, u32 value, s32 count) {
    while (count--) {
        *destination++ = value;
    }
}

void FillMemoryWithByte_8005DC2C(u8 *destination, u32 value, s32 count) {
    while (count--) {
        *destination++ = value;
    }
}

void FillMemoryWords(u32 *destination, u32 value, s32 count) {
    while (count--) {
        *destination++ = value;
    }
}
