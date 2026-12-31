#include "n64/resource/uncompressedasset.h"

#include "common/memory.h"
#include "n64/libultra/include/cache.h"
#include "n64/libultra/include/gbi.h"
#include "n64/race/racegraphicsbegin.h"
#include "n64/resource/resource.h"
#include "n64/runtime/breakpoint.h"

RelocatedAssetHeader *LoadUncompressedRelocatedAsset(RomAssetDescriptor *descriptor) {
    OSIoMesg transfer;
    OSMesg message;
    u8 *initialBase;
    u8 *assetBase;
    u8 *finalBase;
    u32 size;
    u32 romAddress;
    RelocatedAssetHeader *header;
    AssetPointerRelocation *relocations;
    u32 *segments;
    u32 *location;
    u32 mask;
    u32 value;
    u32 offset;
    Gfx *command;

    initialBase = g_pWorkHeapCursor;
    size = descriptor->romSize;
    if ((s32)(unsigned long)g_awRaceDepthBuffer < (s32)(unsigned long)(initialBase + size)) {
        N64_DEBUG_BREAK();
        return 0;
    }
    romAddress = descriptor->romAddress;
    osInvalDCache(initialBase, size);
    osPiStartDma(&transfer,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 romAddress,
                 initialBase,
                 size,
                 &g_adPiDmaCompletionQueue);
    osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
    header = (RelocatedAssetHeader *)((u8 *)g_pWorkHeapCursor +
                                      (descriptor->headerOffset & ASSET_RELOCATION_OFFSET_MASK));
    assetBase = g_pWorkHeapCursor;
    relocations = header->pointerRelocationsOffset ?
                      (AssetPointerRelocation *)(assetBase + (header->pointerRelocationsOffset &
                                                              ASSET_RELOCATION_OFFSET_MASK)) :
                      0;
    segments =
        header->segmentCommandsOffset ?
            (u32 *)(assetBase + (header->segmentCommandsOffset & ASSET_RELOCATION_OFFSET_MASK)) :
            0;
    if (relocations) {
        while (relocations->location) {
            location = (u32 *)(assetBase + (relocations->location & ASSET_RELOCATION_OFFSET_MASK));
            mask = relocations->mask;
            value = *location;
            relocations++;
            offset = value & mask & ASSET_RELOCATION_OFFSET_MASK;
            offset += (u32)(unsigned long)assetBase;
            offset &= mask;
            value &= ~mask;
            *location = value | offset;
        }
    }
    if (segments && *segments) {
        do {
            command = (Gfx *)(assetBase + (*segments & ASSET_RELOCATION_OFFSET_MASK));
            gSPSegment(command, descriptor->segmentSelector, osVirtualToPhysical(assetBase));
            segments++;
        } while (*segments);
    }
    finalBase = g_pWorkHeapCursor;
    header->root = finalBase + ((u32)(unsigned long)header->root & ASSET_RELOCATION_OFFSET_MASK);
    g_pWorkHeapCursor = finalBase + descriptor->romSize;
    osWritebackDCacheAll();
    return header;
}
