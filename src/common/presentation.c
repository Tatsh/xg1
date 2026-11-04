#include "presentation.h"

#include "memory.h"
#include "resource.h"
#include "sceneanimation.h"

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
