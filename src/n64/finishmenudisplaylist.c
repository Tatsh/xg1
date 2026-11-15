#include "n64/drafts/gamescheduler.h"
#include "n64/graphicsmemory.h"
#include "n64/libultra/include/cache.h"

void FinishMenuDisplayList(void) {
    if (g_nScreenshotCapturePhase == SCHEDULER_SCREENSHOT_FILL_PHASE) {
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adScreenshotCaptureFullScreenFill);
    }
    gDPFullSync(g_pGraphicsCommandWriteCursor++);
    gSPEndDisplayList(g_pGraphicsCommandWriteCursor++);
    osWritebackDCacheAll();
}
