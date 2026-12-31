#include "common/memory.h"
#include "n64/frontend/cheatlabel.h"
#include "n64/frontend/menufade.h"
#include "n64/graphics/framebuffer.h"
#include "n64/resource/resource.h"
#include "n64/results/presentation.h"
#include "n64/results/resultnotification.h"
#include "n64/scene/multipartmodel.h"
#include "n64/scene/scheduledanimationload.h"

enum {
    RESULT_NOTIFICATION_PRESENTATION_RESOURCE = 2,
    RESULT_NOTIFICATION_ANIMATION_RESOURCE = 15,
    RESULT_NOTIFICATION_STATE_BYTES = 0xf48,
    RESULT_NOTIFICATION_UNLOCK_FIRST = 1,
    RESULT_NOTIFICATION_UNLOCK_SECOND = 2,
    RESULT_NOTIFICATION_UNLOCK_THIRD = 3,
    RESULT_NOTIFICATION_UNLOCK_CHEAT = 4,
    RESULT_NOTIFICATION_FIRST_MODEL = 8,
    RESULT_NOTIFICATION_SECOND_MODEL = 9,
    RESULT_NOTIFICATION_THIRD_MODEL = 10,
    RESULT_NOTIFICATION_CHEAT_MODEL = 11
};

void InitializeResultNotificationPresentation(void) {
    SceneAnimationState *state;

    g_nResultNotificationTextFullyVisible = 0;
    SaveHeapCheckpoint();
    LoadScenePresentationResources(RESULT_NOTIFICATION_PRESENTATION_RESOURCE);
    switch (g_nPostRaceUnlockKind) {
    case RESULT_NOTIFICATION_UNLOCK_FIRST:
        g_nSceneAnimationSelectedModel = RESULT_NOTIFICATION_FIRST_MODEL;
        break;
    case RESULT_NOTIFICATION_UNLOCK_SECOND:
        g_nSceneAnimationSelectedModel = RESULT_NOTIFICATION_SECOND_MODEL;
        break;
    case RESULT_NOTIFICATION_UNLOCK_THIRD:
        g_nSceneAnimationSelectedModel = RESULT_NOTIFICATION_THIRD_MODEL;
        break;
    case RESULT_NOTIFICATION_UNLOCK_CHEAT:
        g_nSceneAnimationSelectedModel = RESULT_NOTIFICATION_CHEAT_MODEL;
        g_nSceneAnimationCheatCodeIndex = g_nPostRaceUnlockItem;
        break;
    }
    g_wResultPresentationStateHandle =
        AllocateMovableResourceHandle(RESULT_NOTIFICATION_STATE_BYTES);
    state = GetResourceHandlePointer(g_wResultPresentationStateHandle);
    g_wResultPresentationDataHandle =
        LoadResourceWithMovableHandle(RESULT_NOTIFICATION_ANIMATION_RESOURCE);
    ResetSceneAnimationState(state);
    InitializeSceneAnimationState(GetResourceHandlePointer(g_wResultPresentationDataHandle), state);
    g_nClearFramebufferBeforeMenuDraw = 0;
    g_pSceneAnimationBackgroundRenderer = ClearFramebufferToRgb;
}
