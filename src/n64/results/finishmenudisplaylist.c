#include "n64/libultra/include/cache.h"
#include "n64/runtime/gamescheduler.h"
#include "n64/runtime/graphicsmemory.h"

void FinishMenuDisplayList(void) {
    if (g_nScreenshotCapturePhase == SCHEDULER_SCREENSHOT_FILL_PHASE) {
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adScreenshotCaptureFullScreenFill);
    }
    gDPFullSync(g_pGraphicsCommandWriteCursor++);
    gSPEndDisplayList(g_pGraphicsCommandWriteCursor++);
    osWritebackDCacheAll();
}
