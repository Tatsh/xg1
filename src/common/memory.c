#include "memory.h"

void *GetWorkHeapCursor(void) {
    return g_pWorkHeapCursor;
}

void SaveHeapCheckpoint(void) {
    g_pSavedHeapTop = g_pWorkHeapCursor;
}

void RestoreHeapCheckpoint(void) {
    g_pWorkHeapCursor = g_pSavedHeapTop;
}
