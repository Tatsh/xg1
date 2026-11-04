#include "memory.h"

void *memcpy(void *destination, const void *source, size_t count) {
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
