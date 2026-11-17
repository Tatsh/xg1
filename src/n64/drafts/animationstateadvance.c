#include <stddef.h>

#include "common/animationposition.h"
#include "common/sceneanimation.h"
#include "n64/drafts/playlistsound.h"

void AdvanceSceneAnimationState(SceneAnimationState *state, f32 frames) {
    SceneAnimationSlot *slot;
    SceneAnimationScalarKey *key;
    s32 index;
    u32 *currentFrame;
    u32 keyIndex;
    u32 sound;
    u32 nextFrame;
    s32 kind;
    u32 soundParameter;
    u32 offset;

    if (state->frame >= state->frameCount - 1) {
        return;
    }
    state->frameFraction += frames;
    if (state->frameFraction >= g_flSceneAnimationFrameFractionUnit) {
        state->frameFraction = 0;
        state->frame++;
    }
    index = 0;
    currentFrame = &state->frame;
    offset = offsetof(ScenePlaylistAnimationPrefixCandidate, slots);
    do {
        slot = (SceneAnimationSlot *)((u8 *)state + offset);
        if (slot->active) {
            keyIndex = slot->frameKeys ? slot->frameKeys[state->frame].keyIndex : 0;
            key = &slot->scalarKeys[keyIndex];
            kind = slot->kind;
            soundParameter = key->soundParameter;
            sound = key->frame == state->frame && state->frameFraction == 0 ? key->sound : 0;
            PlaySceneAnimationSoundEvent(kind, slot, soundParameter, sound);
            nextFrame = state->frameCount - 1;
            if (nextFrame >= *currentFrame + 1) {
                nextFrame = *currentFrame + 1;
            }
            InterpolateSceneAnimationSlotPosition(
                slot, *currentFrame, nextFrame, state->frameFraction);
        } else if (slot->kind >= 0) {
            slot->inactiveFrames++;
        }
        index++;
        offset += sizeof(SceneAnimationSlot);
    } while (index < SCENE_PLAYLIST_SLOT_COUNT);
}
