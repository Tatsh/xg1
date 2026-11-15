#include "common/memory.h"

#include "n64/breakpoint.h"
#include "n64/racegraphicsbegin.h"

enum { MAIN_RESOURCE_ARENA_ALIGNMENT = 16 };

s32 CompareMemoryBytes(const u8 *first, const u8 *second, s32 count) {
    while (count--) {
        if (*first < *second) {
            return -1;
        }
        if (*first > *second) {
            return 1;
        }
        first++;
        second++;
    }
    return 0;
}

void *GetWorkHeapCursor(void) {
    return g_pWorkHeapCursor;
}

void *AllocateMainResourceArena(u32 size) {
    u32 alignedSize;
    void **cursor;
    u8 *current;
    u8 *next;

    alignedSize = (size + MAIN_RESOURCE_ARENA_ALIGNMENT - 1) & -MAIN_RESOURCE_ARENA_ALIGNMENT;
    cursor = &g_pWorkHeapCursor;
    current = *cursor;
    next = current + alignedSize;
    if ((s32)(unsigned long)g_awRaceDepthBuffer < (s32)(unsigned long)next) {
        N64_DEBUG_BREAK();
        return 0;
    }
    *cursor = next;
    return current;
}

void SaveHeapCheckpoint(void) {
    g_pSavedHeapTop = g_pWorkHeapCursor;
}

void RestoreHeapCheckpoint(void) {
    g_pWorkHeapCursor = g_pSavedHeapTop;
}
