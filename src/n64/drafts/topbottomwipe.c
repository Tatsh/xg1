#include "n64/drafts/gamescheduler.h"
#include "n64/drafts/racehud.h"
#include "n64/drafts/transitionpattern.h"

void RenderTopBottomScreenWipe(f32 amount) {
    f32 extent = amount * (TRANSITION_HEIGHT / 2.0f);
    f32 red;
    s32 height;
    u16 color;

    if (!(extent <= TRANSITION_HEIGHT / 2.0f)) {
        extent = TRANSITION_HEIGHT / 2.0f;
    }
    height = (s32)extent;
    red = TRANSITION_OPAQUE_ALPHA - amount * TRANSITION_OPAQUE_ALPHA;
    if (!(0.0f <= red)) {
        red = 0.0f;
    }
    color = GPACK_RGBA5551((u32)red, 0, 0, 1);

    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++, (color << 16) | color);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 0, 0, TRANSITION_WIDTH - 1, height);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++,
                     0,
                     TRANSITION_HEIGHT - 1 - height,
                     TRANSITION_WIDTH - 1,
                     TRANSITION_HEIGHT - 1);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
}
