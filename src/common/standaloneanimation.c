#include "resource.h"
#include "sceneanimation.h"

void StopStandaloneSceneAnimationPlayback(void) {
    ReleaseSceneAnimationSlotKinds(
        GetResourceHandlePointer(g_wStandaloneSceneAnimationStateHandle));
    FreeMovableResourceHandle(g_wStandaloneSceneAnimationStateHandle);
    FreeMovableResourceHandle(g_wStandaloneSceneAnimationDataHandle);
}
