#include "common/memory.h"
#include "n64/runtime/mainthread.h"

void ResetWorkHeap(void) {
    void *base = g_pHeapResetBase;
    void **cursor = &g_pWorkHeapCursor;

    if (base) {
        *cursor = base;
    } else {
        *cursor = g_abDefaultWorkHeap;
    }
}
