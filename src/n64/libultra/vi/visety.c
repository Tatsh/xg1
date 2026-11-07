#include "vi.h"

void osViSetYScale(f32 scale) {
    register u32 interruptMask;

    interruptMask = __osDisableInt();
    g_pViNextContext->yScale.factor = scale;
    g_pViNextContext->state |= VI_STATE_YSCALE_UPDATED;
    __osRestoreInt(interruptMask);
}
