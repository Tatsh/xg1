#include "vi.h"

void osViBlack(u8 active) {
    register u32 interruptMask;

    interruptMask = __osDisableInt();
    if (active) {
        g_pViNextContext->state |= VI_STATE_BLACK;
    } else {
        g_pViNextContext->state &= ~VI_STATE_BLACK;
    }
    __osRestoreInt(interruptMask);
}
