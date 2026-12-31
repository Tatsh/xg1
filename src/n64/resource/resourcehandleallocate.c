#include "n64/resource/resource.h"

#define RESOURCE_HEAP_ALIGNMENT 16U

u16 AllocateMovableResourceHandle(u32 size) {
    u16 handle = g_wMovableResourceFreeHandleHead;
    ResourceHeapFreeBlock *previous = &g_adMovableResourceFreeListSentinel;
    ResourceHeapFreeBlock *block = previous->next;

    if (handle == 0) {
        return 0;
    }

    g_wMovableResourceFreeHandleHead = g_pMovableResourceHandleEntries[handle].state.nextFreeHandle;
    size = (size + RESOURCE_HEAP_ALIGNMENT - 1) & ~(RESOURCE_HEAP_ALIGNMENT - 1);
    if (size < sizeof(ResourceHeapFreeBlock)) {
        size = sizeof(ResourceHeapFreeBlock);
    }

    while (block != 0) {
        if (block->size >= size) {
            if (block->size - sizeof(ResourceHeapFreeBlock) >= size) {
                ResourceHeapFreeBlock *remainder = (ResourceHeapFreeBlock *)((u8 *)block + size);

                g_pMovableResourceHandleEntries[handle].data = block;
                g_pMovableResourceHandleEntries[handle].state.allocationSize = size;
                previous->next = remainder;
                remainder->size = block->size - size;
                previous->next->next = block->next;
            } else {
                g_pMovableResourceHandleEntries[handle].data = block;
                g_pMovableResourceHandleEntries[handle].state.allocationSize = block->size;
                previous->next = block->next;
            }
            return handle;
        }
        previous = block;
        block = block->next;
    }
    return 0;
}
