#include "common/memory.h"
#include "n64/resource.h"

void CompactMovableResourceHeap(void) {
    ResourceHeapFreeBlock **freeHead;
    ResourceHeapFreeBlock *freeSentinel;
    ResourceHeapFreeBlock *next;
    ResourceHeapFreeBlock *block;
    ResourceHandleEntry **entries;
    ResourceHandleEntry *entry;
    u32 handle;
    u32 handleOffset;
    u32 freeSize;

    freeHead = &g_adMovableResourceFreeListSentinel.next;
    block = *freeHead;
    if (block == 0) {
        return;
    }
    if (block->next == 0) {
        return;
    }

    freeSentinel = &g_adMovableResourceFreeListSentinel;
    entries = &g_pMovableResourceHandleEntries;
    goto merge;

scan:
    handle = 0;
scanEntry:
    handleOffset = handle * sizeof(ResourceHandleEntry);
    entry = &(*entries)[handle];
    freeSize = block->size;
    if (entry->data == (u8 *)block + freeSize) {
        next = block->next;
        MoveOverlappingMemory((u8 *)block, entry->data, entry->state.allocationSize);
        entry = (ResourceHandleEntry *)((u8 *)*entries + handleOffset);
        entry->data = block;
        block = (ResourceHeapFreeBlock *)((u8 *)block + entry->state.allocationSize);
        block->size = freeSize;
        block->next = next;
        freeSentinel->next = block;
        goto merge;
    }
    handle++;
    if (handle < RESOURCE_HANDLE_COUNT) {
        goto scanEntry;
    }

merge:
    if ((u8 *)block + block->size == (u8 *)block->next) {
        block->size += block->next->size;
        block->next = block->next->next;
        if (block->next != 0) {
            goto merge;
        }
        return;
    }
    goto scan;
}
