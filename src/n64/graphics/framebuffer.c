#include "n64/graphics/framebuffer.h"

#include "n64/runtime/graphicsmemory.h"

#ifndef XG1_FRAMEBUFFER_CLEAR_DEFINITION
#define XG1_FRAMEBUFFER_CLEAR_DEFINITION
#endif

XG1_FRAMEBUFFER_CLEAR_DEFINITION void ClearFramebufferToRgb(s32 red, s32 green, s32 blue) {
    u32 color;

    color = GPACK_RGBA5551(red, green, blue, 1);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++, (color << 16) | color);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_NOOP, G_RM_NOOP2);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 0, 0, 319, 239);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
}
