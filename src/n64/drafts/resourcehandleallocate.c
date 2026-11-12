#include "n64/resource.h"

#define RESOURCE_HEAP_ALIGNMENT 16U

u16 AllocateMovableResourceHandle(u32 size) {
    u16 *freeHead = &g_wMovableResourceFreeHandleHead;
    ResourceHandleEntry **entries;
    u16 handle = *freeHead;
    ResourceHeapFreeBlock *previous = &g_adMovableResourceFreeListSentinel;
    ResourceHeapFreeBlock *block = previous->next;

    if (handle == 0) {
        return 0;
    }

    entries = &g_pMovableResourceHandleEntries;
    *freeHead = (*entries)[handle].state.nextFreeHandle;
    size = (size + RESOURCE_HEAP_ALIGNMENT - 1) & ~(RESOURCE_HEAP_ALIGNMENT - 1);
    if (size < sizeof(ResourceHeapFreeBlock)) {
        size = sizeof(ResourceHeapFreeBlock);
    }

    while (block != 0) {
        if (block->size >= size) {
            if (block->size - sizeof(ResourceHeapFreeBlock) >= size) {
                ResourceHeapFreeBlock *remainder = (ResourceHeapFreeBlock *)((u8 *)block + size);
                ResourceHandleEntry *entry = &(*entries)[handle];

                entry->data = block;
                entry->state.allocationSize = size;
                previous->next = remainder;
                remainder->size = block->size - size;
                previous->next->next = block->next;
            } else {
                ResourceHandleEntry *entry = &(*entries)[handle];

                entry->data = block;
                entry->state.allocationSize = block->size;
                previous->next = block->next;
            }
            return handle;
        }
        previous = block;
        block = block->next;
    }
    return 0;
}
