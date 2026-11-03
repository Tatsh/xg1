#ifndef XG1_LZSS_H
#define XG1_LZSS_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80056fac */
void DecodeLzssStream(u32 romAddress, void *destination, s32 decodedSize, u32 compressedSize);

/** @ghidraAddress USA: 0x80058594 */
void DecompressLzssRomStream(u32 romAddress, void *destination, s32 decodedSize);

#endif
