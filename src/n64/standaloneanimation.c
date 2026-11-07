#include "resource.h"
#include "scene.h"
#include "sceneanimation.h"

enum { STANDALONE_ANIMATION_UPDATES_PER_TICK = 2 };

void UpdateStandaloneSceneAnimationPlayback(void) {
    SceneAnimationState *state;

    state = GetResourceHandlePointer(g_wStandaloneSceneAnimationStateHandle);
    AdvanceSceneAnimationState(state, 1.0f);
    if (state->frame >= state->frameCount - 1) {
        SeekSceneAnimationFrame(state, 0, SCENE_ANIMATION_REBUILD_SLOTS);
    }
    g_nStandaloneAnimationTickDivider = (s32)((u32)g_nStandaloneAnimationTickDivider + 1);
    if (g_nStandaloneAnimationTickDivider >= STANDALONE_ANIMATION_UPDATES_PER_TICK) {
        g_nStandaloneAnimationTickDivider = 0;
        g_nSimulationTick = (s32)((u32)g_nSimulationTick + 1);
    }
}

void StopStandaloneSceneAnimationPlayback(void) {
    ReleaseSceneAnimationSlotKinds(
        GetResourceHandlePointer(g_wStandaloneSceneAnimationStateHandle));
    FreeMovableResourceHandle(g_wStandaloneSceneAnimationStateHandle);
    FreeMovableResourceHandle(g_wStandaloneSceneAnimationDataHandle);
}
