#include "common/sceneanimation.h"
#include "n64/scene/orderedanimation.h"
#include "n64/scene/scenehooks.h"

enum { SCENE_ANIMATION_SLOT_UNASSIGNED = -1, SCENE_ANIMATION_SLOT_RELEASE = 1 };

void ReleaseSceneAnimationSlotKinds(SceneAnimationState *state) {
    SceneAnimationRenderState *renderState;
    s32 index;

    renderState = (SceneAnimationRenderState *)state;
    for (index = 0; index < SCENE_PLAYLIST_SLOT_COUNT; index++) {
        if (renderState->animation.slots[index].kind >= 0) {
            SkipSceneAnimationSlotReuseCleanup(renderState->animation.slots[index].kind,
                                               &renderState->animation.slots[index],
                                               SCENE_ANIMATION_SLOT_RELEASE);
            renderState->animation.slots[index].kind = SCENE_ANIMATION_SLOT_UNASSIGNED;
        }
    }
}
