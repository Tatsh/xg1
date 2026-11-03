#include "memory.h"

u8 *CopyBytesAndReturnEnd(u8 *destination, const u8 *source, u32 count) {
    return CopyBytesForward(destination, source, count) + count;
}
