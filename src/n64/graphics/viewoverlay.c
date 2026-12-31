#include "n64/graphics/viewoverlay.h"

#include "n64/runtime/graphicsmemory.h"

void DrawHorizontalViewportDivider(void) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    (GPACK_RGBA5551(0, 0, 0, 1) << 16) | GPACK_RGBA5551(0, 0, 0, 1));
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 0, 119, 320, 120);
}

void DrawVerticalViewportDivider(void) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    (GPACK_RGBA5551(0, 0, 0, 1) << 16) | GPACK_RGBA5551(0, 0, 0, 1));
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 159, 0, 160, 240);
}

void DrawFourViewportDividers(void) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    (GPACK_RGBA5551(0, 0, 0, 1) << 16) | GPACK_RGBA5551(0, 0, 0, 1));
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 0, 119, 320, 120);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 159, 0, 160, 240);
}

void MaskUnusedLowerRightViewport(void) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    (GPACK_RGBA5551(0, 0, 0, 1) << 16) | GPACK_RGBA5551(0, 0, 0, 1));
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 0, 119, 160, 120);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 159, 0, 160, 120);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 159, 119, 320, 240);
}

void DrawVerticalSplitAndRightDivider(void) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    (GPACK_RGBA5551(0, 0, 0, 1) << 16) | GPACK_RGBA5551(0, 0, 0, 1));
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 160, 119, 320, 120);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 159, 0, 160, 240);
}

void DrawHorizontalSplitAndLowerDivider(void) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    (GPACK_RGBA5551(0, 0, 0, 1) << 16) | GPACK_RGBA5551(0, 0, 0, 1));
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 0, 119, 320, 120);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, 159, 120, 160, 240);
}
