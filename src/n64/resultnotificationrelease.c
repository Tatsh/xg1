#include "common/memory.h"
#include "presentation.h"
#include "resource.h"
#include "sceneanimation.h"

void ReleaseResultNotificationPresentation(void) {
    ReleaseSceneAnimationSlotKinds(GetResourceHandlePointer(g_wResultPresentationStateHandle));
    FreeMovableResourceHandle(g_wResultPresentationStateHandle);
    FreeMovableResourceHandle(g_wResultPresentationDataHandle);
    RestoreHeapCheckpoint();
    g_pSceneAnimationBackgroundRenderer = 0;
}
