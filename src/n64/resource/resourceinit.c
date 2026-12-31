#include "common/memory.h"
#include "n64/resource/resource.h"
#include "n64/resource/romdma.h"

void InitializeMovableResourceHeap(void) {
    u32 i;
    u32 size;

    g_pMovableResourceHandleEntries =
        AllocateMainResourceArena(RESOURCE_HANDLE_COUNT * sizeof(ResourceHandleEntry));
    for (i = 0; i < RESOURCE_HANDLE_COUNT; i++) {
        g_pMovableResourceHandleEntries[i].data = 0;
        g_pMovableResourceHandleEntries[i].state.nextFreeHandle = i + 1;
    }
    g_wMovableResourceFreeHandleHead = RESOURCE_FIRST_HANDLE;
    g_pMovableResourceHandleEntries[RESOURCE_HANDLE_COUNT - 1].state.nextFreeHandle = 0;
    g_adMovableResourceFreeListSentinel.size = 0;
    g_adMovableResourceFreeListSentinel.next = AllocateMainResourceArena(RESOURCE_ARENA_SIZE);
    g_adMovableResourceFreeListSentinel.next->size = RESOURCE_ARENA_SIZE;
    g_adMovableResourceFreeListSentinel.next->next = 0;
    ReadRomWithDoubleBufferedDma(g_dwPermanentResourceArchiveRomOffset,
                                 sizeof(g_dwResourceArchiveEntryCount),
                                 &g_dwResourceArchiveEntryCount);
    size = g_dwResourceArchiveEntryCount * sizeof(ResourceArchiveEntry);
    g_pResourceArchiveIndex = AllocatePermanentResourceBytes(size);
    ReadRomWithDoubleBufferedDma(g_dwPermanentResourceArchiveRomOffset +
                                     RESOURCE_ARCHIVE_INDEX_OFFSET,
                                 size,
                                 g_pResourceArchiveIndex);
}
