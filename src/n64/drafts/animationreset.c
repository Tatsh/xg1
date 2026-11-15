#include "n64/drafts/playlistsound.h"
#include "n64/drafts/scheduledanimationload.h"

enum { SCENE_ANIMATION_UNASSIGNED_KIND = -1 };

void ResetSceneAnimationState(SceneAnimationState *state) {
    ScenePlaylistAnimationPrefixCandidate *animation;
    SceneAnimationSlot *slot;
    s32 i;

    state->data = 0;
    state->frame = 0;
    state->frameFraction = 0;
    state->frameCount = 0;
    state->objectCount = 0;
    animation = (ScenePlaylistAnimationPrefixCandidate *)state;
    for (i = 0; i < SCENE_PLAYLIST_SLOT_COUNT; i++) {
        slot = &animation->slots[i];
        slot->active = 0;
        slot->kind = SCENE_ANIMATION_UNASSIGNED_KIND;
        slot->keyCount = 0;
        slot->inactiveFrames = 0;
        slot->color[0] = 0;
        slot->color[1] = 0;
        slot->color[2] = 0;
        slot->kindParameter.alpha = 0;
        slot->scalarKeys = 0;
        slot->motionKeys = 0;
        slot->frameKeys = 0;
    }
}
