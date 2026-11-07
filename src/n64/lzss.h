#ifndef XG1_LZSS_H
#define XG1_LZSS_H

#include "ultratypes.h"

typedef struct {
    u32 romAddress;
    u32 romSize;
    u32 headerOffset;
    u32 segmentSelector;
} RomAssetDescriptor;

typedef struct {
    void *root;
    u32 pointerRelocationsOffset;
    u32 segmentCommandsOffset;
} RelocatedAssetHeader;

/** @ghidraAddress USA: 0x8004d8f4 */
RelocatedAssetHeader *LoadRelocatedLzssAsset(RomAssetDescriptor *descriptor);

/** @ghidraAddress USA: 0x8004da70 */
RelocatedAssetHeader *LoadUncompressedRelocatedAsset(RomAssetDescriptor *descriptor);

/** @ghidraAddress USA: 0x8004d7a4 */
void RelocatePackedAssetPointers(RelocatedAssetHeader *header,
                                 RomAssetDescriptor *descriptor,
                                 u8 *assetBase);

/** @ghidraAddress USA: 0x80056fac */
void DecodeLzssStream(u32 romAddress, void *destination, s32 decodedSize, u32 compressedSize);

/** @ghidraAddress USA: 0x80058594 */
void DecompressLzssRomStream(u32 romAddress, void *destination, s32 decodedSize);

#endif
