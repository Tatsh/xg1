#include "n64/transition/framebuffertransition.h"

void SelectFramebufferTileTransition(s32 identifier, s32 progress) {
    g_nFramebufferTileTransitionProgress = progress;
    g_pFramebufferTileTransition = g_adFramebufferTileTransitions;
    while (g_pFramebufferTileTransition->identifier &&
           g_pFramebufferTileTransition->identifier != identifier) {
        g_pFramebufferTileTransition++;
    }
}
