#include "n64/resource/resource.h"

#include "n64/resource/lzhuf.h"
#include "n64/resource/lzss.h"
#include "n64/resource/romdma.h"

void GetResourceHeapFreeSpaceStatistics(u32 *total, u32 *largest, u32 *count) {
    ResourceHeapFreeBlock *block = g_adMovableResourceFreeListSentinel.next;

    *total = 0;
    *largest = 0;
    *count = 0;
    while (block) {
        *total += block->size;
        if (block->size > *largest) {
            *largest = block->size;
        }
        (*count)++;
        block = block->next;
    }
}

void *GetResourceHandlePointer(u16 handle) {
    return g_pMovableResourceHandleEntries[handle].data;
}

u32 GetResourceHandleAllocationSize(u16 handle) {
    if (g_pMovableResourceHandleEntries[handle].data) {
        return g_pMovableResourceHandleEntries[handle].state.allocationSize;
    }
    return 0;
}

u32 GetResourceDecodedSize(u32 index) {
    return g_pResourceArchiveIndex[index].decodedSize;
}

s32 DecodeResourceIntoBuffer(u32 index, void *destination) {
    ResourceArchiveEntry *entry = &g_pResourceArchiveIndex[index];

    switch (entry->compressionType) {
    case RESOURCE_COMPRESSION_COPY:
        ReadRomWithDoubleBufferedDma(g_dwPermanentResourceArchiveRomOffset + entry->romOffset,
                                     entry->decodedSize,
                                     destination);
        return 1;
    case RESOURCE_COMPRESSION_LZSS:
        DecodeLzssStream(g_dwPermanentResourceArchiveRomOffset + entry->romOffset,
                         destination,
                         (s32)entry->decodedSize,
                         entry->compressedSize);
        return 1;
    case RESOURCE_COMPRESSION_LHUF:
        DecodeLzhufStream(g_dwPermanentResourceArchiveRomOffset + entry->romOffset,
                          destination,
                          entry->decodedSize);
        return 1;
    default:
        return 0;
    }
}
