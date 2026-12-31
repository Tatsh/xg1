#include "n64/resource/lzhuf.h"

void DecompressLzhufRomStream(u32 romAddress, void *destination, u32 decodedSize) {
    DecodeLzhufStream(romAddress, destination, decodedSize);
}
