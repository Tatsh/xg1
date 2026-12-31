#include "n64/libultra/include/gbi.h"
#include "n64/libultra/include/os.h"
#include "n64/resource/uncompressedasset.h"

void RelocatePackedAssetPointers(RelocatedAssetHeader *header,
                                 RomAssetDescriptor *descriptor,
                                 u8 *assetBase) {
    AssetPointerRelocation *relocations;
    u32 *segments;
    u32 *location;
    u32 mask;
    u32 value;
    u32 offset;
    Gfx *command;

    relocations = header->pointerRelocationsOffset ?
                      (AssetPointerRelocation *)(assetBase + (header->pointerRelocationsOffset &
                                                              ASSET_RELOCATION_OFFSET_MASK)) :
                      0;
    segments =
        header->segmentCommandsOffset ?
            (u32 *)(assetBase + (header->segmentCommandsOffset & ASSET_RELOCATION_OFFSET_MASK)) :
            0;
    if (relocations && relocations->location) {
        do {
            location = (u32 *)(assetBase + (relocations->location & ASSET_RELOCATION_OFFSET_MASK));
            mask = relocations->mask;
            value = *location;
            relocations++;
            offset = value & mask & ASSET_RELOCATION_OFFSET_MASK;
            offset += (u32)(unsigned long)assetBase;
            offset &= mask;
            value &= ~mask;
            *location = value | offset;
        } while (relocations->location);
    }
    if (segments && *segments) {
        do {
            command = (Gfx *)(assetBase + (*segments & ASSET_RELOCATION_OFFSET_MASK));
            segments++;
            gSPSegment(command, descriptor->segmentSelector, osVirtualToPhysical(assetBase));
        } while (*segments);
    }
}
