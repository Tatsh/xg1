#include "vi.h"

void osViSwapBuffer(void *frameBuffer) {
    u32 interruptMask;

    interruptMask = __osDisableInt();
    g_pViNextContext->frameBuffer = frameBuffer;
    g_pViNextContext->state |= VI_STATE_BUFFER_UPDATED;
    __osRestoreInt(interruptMask);
}
