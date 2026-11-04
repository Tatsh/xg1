#include "vi.h"

void osViSwapBuffer(void *frameBuffer) {
    u32 interruptMask;

    interruptMask = __osDisableInt_8007EFB0();
    g_pViNextContext->frameBuffer = frameBuffer;
    g_pViNextContext->state |= VI_STATE_BUFFER_UPDATED;
    __osRestoreInt_8007EFD0(interruptMask);
}
