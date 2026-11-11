#include "resource.h"

#include "lzhuf.h"
#include "lzss.h"
#include "n64/romdma.h"

#define RESOURCE_HEAP_ALIGNMENT 16U

void *AllocatePermanentResourceBytes(u32 size) {
    ResourceHeapFreeBlock *previous = &g_adMovableResourceFreeListSentinel;
    ResourceHeapFreeBlock *block = g_adMovableResourceFreeListSentinel.next;

    size = (size + RESOURCE_HEAP_ALIGNMENT - 1) & ~(RESOURCE_HEAP_ALIGNMENT - 1);
    while (block) {
        ResourceHeapFreeBlock *next = block->next;

        if (!next) {
            break;
        }
        previous = block;
        block = next;
    }
    if (!block || block->size < size) {
        return 0;
    }
    if (block->size - sizeof(ResourceHeapFreeBlock) < size) {
        previous->next = 0;
        return block;
    }
    block->size -= size;
    return (u8 *)block + block->size;
}

void FreeMovableResourceHandle(u16 handle) {
    ResourceHeapFreeBlock *previous = &g_adMovableResourceFreeListSentinel;
    ResourceHeapFreeBlock *current = previous->next;
    ResourceHeapFreeBlock *block = g_pMovableResourceHandleEntries[handle].data;
    u16 *freeHead;

    block->size = g_pMovableResourceHandleEntries[handle].state.allocationSize;
    while (current != 0 && (unsigned long)current < (unsigned long)block) {
        previous = current;
        current = current->next;
    }
    if ((u8 *)block + block->size == (u8 *)current) {
        block->size += current->size;
        current = current->next;
    }
    if (previous != &g_adMovableResourceFreeListSentinel &&
        (u8 *)previous + previous->size == (u8 *)block) {
        previous->size += block->size;
        previous->next = current;
    } else {
        previous->next = block;
        block->next = current;
    }
    freeHead = &g_wMovableResourceFreeHandleHead;
    g_pMovableResourceHandleEntries[handle].data = 0;
    g_pMovableResourceHandleEntries[handle].state.nextFreeHandle = *freeHead;
    *freeHead = handle;
}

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
