#include "resource.h"

void GetResourceHeapFreeSpaceStatistics(u32 *total, u32 *largest, u32 *count) {
    ResourceHeapFreeBlock *block = g_pMovableResourceFreeBlockHead;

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
