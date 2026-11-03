#ifndef XG1_LZSS_H
#define XG1_LZSS_H

#include "ultratypes.h"

typedef struct {
    u32 romAddress;
    u8 unknown[8]; /* +0x04 */
    u32 segmentSelector;
} LzssAssetDescriptor;

typedef struct {
    void *root;
    u8 unknown[8]; /* +0x04: relocation metadata follows the root pointer. */
} RelocatedLzssAssetHeader;

/** @ghidraAddress USA: 0x8004d8f4 */
RelocatedLzssAssetHeader *LoadRelocatedLzssAsset(LzssAssetDescriptor *descriptor);

/** @ghidraAddress USA: 0x80056fac */
void DecodeLzssStream(u32 romAddress, void *destination, s32 decodedSize, u32 compressedSize);

/** @ghidraAddress USA: 0x80058594 */
void DecompressLzssRomStream(u32 romAddress, void *destination, s32 decodedSize);

#endif
