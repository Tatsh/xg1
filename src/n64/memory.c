#include "common/memory.h"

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

void SaveHeapCheckpoint(void) {
    g_pSavedHeapTop = g_pWorkHeapCursor;
}

void RestoreHeapCheckpoint(void) {
    g_pWorkHeapCursor = g_pSavedHeapTop;
}
