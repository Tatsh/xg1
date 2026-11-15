#include "common/memory.h"
#include "n64/drafts/gamescheduler.h"
#include "n64/drafts/mainthread.h"

void ResetWorkHeap(void) {
    void *base = g_pHeapResetBase;

    if (base == 0) {
        base = g_abDefaultWorkHeap;
    }
    g_pWorkHeapCursor = base;
}
