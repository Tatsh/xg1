#include "vi.h"

void osViSetYScale(f32 scale) {
    register u32 interruptMask;

    interruptMask = __osDisableInt_8007EFB0();
    g_pViNextContext->yScale.factor = scale;
    g_pViNextContext->state |= VI_STATE_YSCALE_UPDATED;
    __osRestoreInt_8007EFD0(interruptMask);
}
