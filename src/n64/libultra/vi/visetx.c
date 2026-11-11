#include "vi.h"
#include "viregs.h"

void osViSetXScale(f32 scale) {
    register u32 nominalScale;
    register u32 interruptMask;

    interruptMask = __osDisableInt_8007EFB0();
    g_pViNextContext->xScale.factor = scale;
    g_pViNextContext->state |= VI_STATE_XSCALE_UPDATED;
    nominalScale = g_pViNextContext->mode->comRegs.xScale & VI_SCALE_MASK;
    g_pViNextContext->xScale.registerValue =
        (u32)(g_pViNextContext->xScale.factor * (f32)nominalScale) & VI_SCALE_MASK;
    __osRestoreInt_8007EFD0(interruptMask);
}
