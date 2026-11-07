#include "presentation.h"

#include "common/memory.h"
#include "graphicsmemory.h"
#include "resource.h"
#include "sceneanimation.h"

void RenderResultOutcomePresentation(void) {
    UpdateAndDrawSceneAnimationSlots(GetResourceHandlePointer(g_wResultPresentationStateHandle));
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++, 65535, 65535, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_FOG | G_LIGHTING);
    g_dwRaceHudRenderFrameCounter++;
}

void ReleaseResultOutcomePresentation(void) {
    ReleaseSceneAnimationSlotKinds(GetResourceHandlePointer(g_wResultPresentationStateHandle));
    FreeMovableResourceHandle(g_wResultPresentationStateHandle);
    FreeMovableResourceHandle(g_wResultPresentationDataHandle);
    RestoreHeapCheckpoint();
    g_pSceneAnimationBackgroundRenderer = 0;
}

void ReleaseResultNotificationPresentation(void) {
    ReleaseSceneAnimationSlotKinds(GetResourceHandlePointer(g_wResultPresentationStateHandle));
    FreeMovableResourceHandle(g_wResultPresentationStateHandle);
    FreeMovableResourceHandle(g_wResultPresentationDataHandle);
    RestoreHeapCheckpoint();
    g_pSceneAnimationBackgroundRenderer = 0;
}

int ReturnInactivePresentationStatus(void) {
    return 0;
}

void SkipTournamentBackgroundUpdate(void) {
}
