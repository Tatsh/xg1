#include "vi.h"

void osViSetSpecialFeatures(u32 features) {
    register u32 interruptMask = __osDisableInt();

    if (features & OS_VI_GAMMA_ON) {
        g_pViNextContext->control |= VI_CTRL_GAMMA_ON;
    }
    if (features & OS_VI_GAMMA_OFF) {
        g_pViNextContext->control &= ~VI_CTRL_GAMMA_ON;
    }
    if (features & OS_VI_GAMMA_DITHER_ON) {
        g_pViNextContext->control |= VI_CTRL_GAMMA_DITHER_ON;
    }
    if (features & OS_VI_GAMMA_DITHER_OFF) {
        g_pViNextContext->control &= ~VI_CTRL_GAMMA_DITHER_ON;
    }
    if (features & OS_VI_DIVOT_ON) {
        g_pViNextContext->control |= VI_CTRL_DIVOT_ON;
    }
    if (features & OS_VI_DIVOT_OFF) {
        g_pViNextContext->control &= ~VI_CTRL_DIVOT_ON;
    }
    if (features & OS_VI_DITHER_FILTER_ON) {
        g_pViNextContext->control |= VI_CTRL_DITHER_FILTER_ON;
        g_pViNextContext->control &= ~VI_CTRL_ANTIALIAS_MASK;
    }
    if (features & OS_VI_DITHER_FILTER_OFF) {
        g_pViNextContext->control &= ~VI_CTRL_DITHER_FILTER_ON;
        g_pViNextContext->control |= g_pViNextContext->mode->comRegs.ctrl & VI_CTRL_ANTIALIAS_MASK;
    }
    g_pViNextContext->state |= VI_STATE_CTRL_UPDATED;
    __osRestoreInt(interruptMask);
}
