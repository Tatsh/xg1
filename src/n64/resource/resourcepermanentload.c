#include "n64/resource/lzhuf.h"
#include "n64/resource/lzss.h"
#include "n64/resource/resource.h"
#include "n64/resource/romdma.h"

#define RESOURCE_HEAP_ALIGNMENT 16U

void *LoadResourceIntoPermanentStorage(u32 index) {
    ResourceArchiveEntry *entry;
    ResourceHeapFreeBlock *previous;
    ResourceHeapFreeBlock *block;
    ResourceHeapFreeBlock *next;
    u32 size;
    void *allocation;
    void *result;

    if (index >= g_dwResourceArchiveEntryCount) {
        return 0;
    }

    size = (g_pResourceArchiveIndex[index].decodedSize + RESOURCE_HEAP_ALIGNMENT - 1) &
           ~(RESOURCE_HEAP_ALIGNMENT - 1);
    previous = &g_adMovableResourceFreeListSentinel;
    block = previous->next;
    if (block != 0) {
        while (block != 0) {
            next = block->next;
            if (next == 0) {
                break;
            }
            previous = block;
            block = next;
        }
    }
    if (block == 0 || block->size < size) {
        result = 0;
    } else {
        if (block->size - sizeof(ResourceHeapFreeBlock) >= size) {
            block->size -= size;
            allocation = (u8 *)block + block->size;
        } else {
            previous->next = 0;
            allocation = block;
        }
        result = allocation;
    }
    if (result == 0) {
        return 0;
    }

    entry = g_pResourceArchiveIndex;
    entry += index;
    switch (entry->compressionType) {
    case RESOURCE_COMPRESSION_COPY:
        ReadRomWithDoubleBufferedDma(
            g_dwPermanentResourceArchiveRomOffset + entry->romOffset, entry->decodedSize, result);
        break;
    case RESOURCE_COMPRESSION_LZSS:
        DecodeLzssStream(g_dwPermanentResourceArchiveRomOffset + entry->romOffset,
                         result,
                         (s32)entry->decodedSize,
                         entry->compressedSize);
        break;
    case RESOURCE_COMPRESSION_LHUF:
        DecodeLzhufStream(
            g_dwPermanentResourceArchiveRomOffset + entry->romOffset, result, entry->decodedSize);
        break;
    }
    return result;
}
