#include "memory.h"

u8 *CopyBytesForward(u8 *destination, const u8 *source, u32 count) {
    register u8 *output;
    register const u8 *input;

    output = destination;
    input = source;
    while (count) {
        *output++ = *input++;
        count--;
    }
    return destination;
}
