#include "common/memory.h"
#include "common/sceneanimation.h"
#include "n64/resource/resource.h"
#include "n64/results/presentation.h"

void ReleaseResultOutcomePresentation(void) {
    ReleaseSceneAnimationSlotKinds(GetResourceHandlePointer(g_wResultPresentationStateHandle));
    FreeMovableResourceHandle(g_wResultPresentationStateHandle);
    FreeMovableResourceHandle(g_wResultPresentationDataHandle);
    RestoreHeapCheckpoint();
    g_pSceneAnimationBackgroundRenderer = 0;
}
