#include "common/sceneanimation.h"
#include "n64/resource/resource.h"
#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"

void RenderResultOutcomePresentation(void) {
    UpdateAndDrawSceneAnimationSlots(GetResourceHandlePointer(g_wResultPresentationStateHandle));
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++, 65535, 65535, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_FOG | G_LIGHTING);
    g_dwRaceHudRenderFrameCounter++;
}
