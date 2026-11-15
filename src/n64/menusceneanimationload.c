#include "common/sceneanimation.h"
#include "n64/drafts/orderedanimation.h"
#include "n64/drafts/presentationload.h"
#include "n64/drafts/scheduledanimationload.h"
#include "n64/resource.h"

void LoadMenuSceneAnimation(u32 resourceIndex) {
    SceneAnimationState *state;
    SceneAnimationData *data;
    u16 stateHandle;
    u16 dataHandle;

    LoadScenePresentationResources(SCENE_PRESENTATION_STANDALONE);
    stateHandle = AllocateMovableResourceHandle(sizeof(SceneAnimationRenderState));
    g_wStandaloneSceneAnimationStateHandle = stateHandle;
    state = GetResourceHandlePointer(stateHandle);
    dataHandle = LoadResourceWithMovableHandle(resourceIndex);
    g_wStandaloneSceneAnimationDataHandle = dataHandle;
    ResetSceneAnimationState(state);
    data = GetResourceHandlePointer(g_wStandaloneSceneAnimationDataHandle);
    InitializeSceneAnimationState(data, state);
}
