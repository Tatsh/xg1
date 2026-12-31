#include "n64/graphics/packedgeometry.h"

#include "n64/resource/lzhuf.h"

void InitializePackedGeometryByteDecoder(u32 romAddress) {
    InitializeLzhufByteStream(romAddress);
}

u8 ReadPackedGeometryDecodedByte(void) {
    return (u8)DecodeNextLzhufByte();
}

u32 ReadPackedGeometryDecodedWord(void) {
    u32 highByte;

    highByte = (u8)DecodeNextLzhufByte();
    highByte <<= 8;
    return (u8)DecodeNextLzhufByte() | highByte;
}
