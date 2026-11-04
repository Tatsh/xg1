#include "framebuffertransition.h"

#include "graphicsmemory.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) >= (b) ? (a) : (b))

void SelectFramebufferTileTransition(s32 identifier, s32 progress) {
    g_nFramebufferTileTransitionProgress = progress;
    g_pFramebufferTileTransition = g_adFramebufferTileTransitions;
    while (g_pFramebufferTileTransition->identifier &&
           g_pFramebufferTileTransition->identifier != identifier) {
        g_pFramebufferTileTransition++;
    }
}

void SetFramebufferFoldFade(s32 progress) {
    gDPSetCombineLERP(g_pGraphicsCommandWriteCursor++,
                      PRIMITIVE,
                      TEXEL0,
                      PRIMITIVE_ALPHA,
                      TEXEL0,
                      0,
                      0,
                      0,
                      TEXEL0,
                      PRIMITIVE,
                      TEXEL0,
                      PRIMITIVE_ALPHA,
                      TEXEL0,
                      0,
                      0,
                      0,
                      TEXEL0);
    gDPSetPrimColor(
        g_pGraphicsCommandWriteCursor++,
        0,
        0,
        0,
        0,
        0,
        MAX(0, MIN(progress >> FRAMEBUFFER_FOLD_ALPHA_SHIFT, FRAMEBUFFER_FOLD_MAX_ALPHA)));
}
