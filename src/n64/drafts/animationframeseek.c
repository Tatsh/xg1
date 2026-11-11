#include "common/animationinit.h"
#include "n64/drafts/playlistsound.h"

enum {
    SCENE_ANIMATION_RESOURCE_OBJECT_COUNT_OFFSET = 8,
    SCENE_ANIMATION_RESOURCE_FRAME_COUNT_OFFSET = 12,
    SCENE_ANIMATION_RESOURCE_DESCRIPTORS_OFFSET = 16
};

void SeekSceneAnimationFrame(SceneAnimationState *state, s32 frame, s32 rebuildSlots) {
    ScenePlaylistAnimationPrefixCandidate *animation;
    SceneAnimationSlotDescriptor *descriptor;
    u8 *resourceBase;
    u32 *currentFrame;
    u32 previousFrame;
    u32 frameCount;
    s32 index;

    if (rebuildSlots) {
        resourceBase = (u8 *)state->data;
        if (resourceBase) {
            state->data = (SceneAnimationData *)resourceBase;
            state->frame = 0;
            state->frameFraction = 0;
            state->frameCount =
                *(u32 *)(resourceBase + SCENE_ANIMATION_RESOURCE_FRAME_COUNT_OFFSET);
            state->objectCount =
                *(u32 *)(resourceBase + SCENE_ANIMATION_RESOURCE_OBJECT_COUNT_OFFSET);
            descriptor =
                (SceneAnimationSlotDescriptor *)(resourceBase +
                                                 SCENE_ANIMATION_RESOURCE_DESCRIPTORS_OFFSET);
            animation = (ScenePlaylistAnimationPrefixCandidate *)state;
            for (index = SCENE_PLAYLIST_SLOT_COUNT - 1; index >= 0; index--) {
                animation->slots[index].active = 0;
            }
            for (index = 0; (u32)index < state->objectCount; index++) {
                AssignSceneAnimationSlot(state, descriptor++, resourceBase);
            }
        }
        for (index = 0; index < frame; index++) {
            AdvanceSceneAnimationState(state, 1.0f);
        }
    } else {
        currentFrame = &state->frame;
        frameCount = state->frameCount;
        if (frameCount - 1 < (u32)frame) {
            if (frameCount == 1) {
                previousFrame = (u32)-1;
                goto setFrame;
            }
        } else if (frame == 0) {
            previousFrame = (u32)-1;
            goto setFrame;
        } else {
            frameCount = state->frameCount;
        }
        previousFrame = frameCount - 1 < (u32)frame ? frameCount - 2 : frame - 1;
    setFrame:
        *currentFrame = previousFrame;
        state->frameFraction = 0;
        AdvanceSceneAnimationState(state, 1.0f);
    }
}
