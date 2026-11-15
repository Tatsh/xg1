#include "common/sceneanimation.h"
#include "n64/drafts/orderedanimation.h"
#include "n64/scenehooks.h"

enum { SCENE_ANIMATION_SLOT_UNASSIGNED = -1, SCENE_ANIMATION_SLOT_RELEASE = 1 };

void ReleaseSceneAnimationSlotKinds(SceneAnimationState *state) {
    SceneAnimationRenderState *renderState;
    SceneAnimationSlot *slot;
    s32 index;

    renderState = (SceneAnimationRenderState *)state;
    slot = &renderState->animation.slots[0];
    for (index = 0; index < SCENE_PLAYLIST_SLOT_COUNT; index++) {
        if (slot->kind >= 0) {
            SkipSceneAnimationSlotReuseCleanup(
                slot->kind, &renderState->animation.slots[index], SCENE_ANIMATION_SLOT_RELEASE);
            slot->kind = SCENE_ANIMATION_SLOT_UNASSIGNED;
        }
        slot++;
    }
}
