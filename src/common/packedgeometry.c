#include "packedgeometry.h"

#include "lzhuf.h"

void InitializePackedGeometryByteDecoder(u32 romAddress) {
    InitializeLzhufByteStream(romAddress);
}

u8 ReadPackedGeometryDecodedByte(void) {
    return (u8)DecodeNextLzhufByte();
}
