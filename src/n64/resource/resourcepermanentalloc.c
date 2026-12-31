#include "n64/resource/resource.h"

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
