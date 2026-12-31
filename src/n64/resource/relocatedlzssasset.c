#include "n64/libultra/include/cache.h"
#include "n64/libultra/include/gbi.h"
#include "n64/libultra/include/os.h"
#include "n64/resource/uncompressedasset.h"

RelocatedAssetHeader *LoadRelocatedLzssAsset(RomAssetDescriptor *descriptor) {
    RelocatedAssetHeader *header;
    AssetPointerRelocation *relocations;
    u32 *segments;
    u32 *location;
    u32 mask;
    u32 value;
    u32 offset;
    Gfx *command;

    header = LoadLzssResourceIntoHeap(descriptor->romAddress);
    relocations = header->pointerRelocationsOffset ?
                      (AssetPointerRelocation *)((u8 *)header + (header->pointerRelocationsOffset &
                                                                 ASSET_RELOCATION_OFFSET_MASK)) :
                      0;
    segments =
        header->segmentCommandsOffset ?
            (u32 *)((u8 *)header + (header->segmentCommandsOffset & ASSET_RELOCATION_OFFSET_MASK)) :
            0;
    if (relocations) {
        while (relocations->location) {
            location =
                (u32 *)((u8 *)header + (relocations->location & ASSET_RELOCATION_OFFSET_MASK));
            mask = relocations->mask;
            value = *location;
            relocations++;
            offset = value & mask & ASSET_RELOCATION_OFFSET_MASK;
            offset += (u32)(unsigned long)header;
            offset &= mask;
            value &= ~mask;
            *location = value | offset;
        }
    }
    if (segments && *segments) {
        do {
            command = (Gfx *)((u8 *)header + (*segments & ASSET_RELOCATION_OFFSET_MASK));
            gSPSegment(command, descriptor->segmentSelector, osVirtualToPhysical(header));
            segments++;
        } while (*segments);
    }
    header->root = (u8 *)header + ((u32)(unsigned long)header->root & ASSET_RELOCATION_OFFSET_MASK);
    osWritebackDCacheAll();
    return header;
}
