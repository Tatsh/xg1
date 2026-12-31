#include "common/memory.h"

void SaveHeapCheckpoint(void) {
    g_pSavedHeapTop = g_pWorkHeapCursor;
}

void RestoreHeapCheckpoint(void) {
    g_pWorkHeapCursor = g_pSavedHeapTop;
}
