#include "n64/audio/playlistsound.h"
#include "n64/scene/scheduledanimationload.h"

enum { SCENE_ANIMATION_UNASSIGNED_KIND = -1 };

void ResetSceneAnimationState(SceneAnimationState *state) {
    ScenePlaylistAnimationPrefixCandidate *animation;
    s32 i;

    state->data = 0;
    state->frame = 0;
    state->frameFraction = 0;
    state->frameCount = 0;
    state->objectCount = 0;
    animation = (ScenePlaylistAnimationPrefixCandidate *)state;
    for (i = 0; i < SCENE_PLAYLIST_SLOT_COUNT; i++) {
        animation->slots[i].active = 0;
        animation->slots[i].kind = SCENE_ANIMATION_UNASSIGNED_KIND;
        animation->slots[i].keyCount = 0;
        animation->slots[i].inactiveFrames = 0;
        animation->slots[i].kindParameter.alpha = 0;
        animation->slots[i].color[2] = 0;
        animation->slots[i].color[1] = 0;
        animation->slots[i].color[0] = 0;
        animation->slots[i].scalarKeys = 0;
        animation->slots[i].motionKeys = 0;
        animation->slots[i].frameKeys = 0;
    }
}
