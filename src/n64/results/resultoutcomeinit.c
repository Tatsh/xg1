#include "common/memory.h"
#include "n64/frontend/menufade.h"
#include "n64/graphics/framebuffer.h"
#include "n64/resource/resource.h"
#include "n64/results/postraceresults.h"
#include "n64/results/presentation.h"
#include "n64/results/presentationload.h"
#include "n64/results/resultsinit.h"
#include "n64/scene/multipartmodel.h"

enum {
    RESULT_OUTCOME_PRESENTATION_RESOURCE = SCENE_PRESENTATION_RESULTS,
    RESULT_OUTCOME_STATE_BYTES = 0xf48,
    RESULT_OUTCOME_FIRST_RESULT = 0,
    RESULT_OUTCOME_SECOND_RESULT = 1,
    RESULT_OUTCOME_FIRST_ANIMATION_RESOURCE = 13,
    RESULT_OUTCOME_SECOND_ANIMATION_RESOURCE = 16,
    RESULT_OUTCOME_OTHER_ANIMATION_RESOURCE = 48
};

void InitializeResultOutcomePresentation(void) {
    SceneAnimationState *state;

    SaveHeapCheckpoint();
    LoadScenePresentationResources(RESULT_OUTCOME_PRESENTATION_RESOURCE);
    g_nSceneAnimationSelectedModel = g_nPostRaceProgressionPortrait;
    g_wResultPresentationStateHandle = AllocateMovableResourceHandle(RESULT_OUTCOME_STATE_BYTES);
    state = GetResourceHandlePointer(g_wResultPresentationStateHandle);
    if (g_nPostRaceProgressionResult == RESULT_OUTCOME_FIRST_RESULT) {
        g_wResultPresentationDataHandle =
            LoadResourceWithMovableHandle(RESULT_OUTCOME_FIRST_ANIMATION_RESOURCE);
    } else if (g_nPostRaceProgressionResult == RESULT_OUTCOME_SECOND_RESULT) {
        g_wResultPresentationDataHandle =
            LoadResourceWithMovableHandle(RESULT_OUTCOME_SECOND_ANIMATION_RESOURCE);
    } else {
        g_wResultPresentationDataHandle =
            LoadResourceWithMovableHandle(RESULT_OUTCOME_OTHER_ANIMATION_RESOURCE);
    }
    ResetSceneAnimationState(state);
    InitializeSceneAnimationState(GetResourceHandlePointer(g_wResultPresentationDataHandle), state);
    g_nClearFramebufferBeforeMenuDraw = 0;
    g_pSceneAnimationBackgroundRenderer = ClearFramebufferToRgb;
}
