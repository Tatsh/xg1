#include "vi.h"

void osViSetMode(OSViMode *mode) {
    register u32 interruptMask;

    interruptMask = __osDisableInt();
    g_pViNextContext->mode = mode;
    g_pViNextContext->state = VI_STATE_MODE_UPDATED;
    g_pViNextContext->control = g_pViNextContext->mode->comRegs.ctrl;
    __osRestoreInt(interruptMask);
}
