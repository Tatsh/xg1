#include "n64/resource/lzss.h"

void DecompressLzssRomStream(u32 romAddress, void *destination, s32 decodedSize) {
    DecodeLzssStream(romAddress, destination, decodedSize, LZSS_WRAPPER_COMPRESSED_LIMIT);
}
