#include "audio.h"

void alCopy(void *source, void *destination, s32 length) {
    u8 *sourceBytes = source;
    u8 *destinationBytes = destination;
    s32 index;

    for (index = 0; index < length; ++index) {
        *destinationBytes++ = *sourceBytes++;
    }
}
