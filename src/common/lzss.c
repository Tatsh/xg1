#include "lzss.h"

void DecompressLzssRomStream(u32 romAddress, void *destination, s32 decodedSize) {
    DecodeLzssStream(romAddress, destination, decodedSize, 0x7FFFFFFF);
}
