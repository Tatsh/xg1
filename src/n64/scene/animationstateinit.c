#include "common/animationinit.h"
#include "n64/audio/playlistsound.h"
#include "n64/scene/scheduledanimationload.h"

enum {
    SCENE_ANIMATION_RESOURCE_OBJECT_COUNT_OFFSET = 8,
    SCENE_ANIMATION_RESOURCE_FRAME_COUNT_OFFSET = 12,
    SCENE_ANIMATION_RESOURCE_DESCRIPTORS_OFFSET = 16
};

void InitializeSceneAnimationState(SceneAnimationData *data, SceneAnimationState *state) {
    ScenePlaylistAnimationPrefixCandidate *animation;
    SceneAnimationSlotDescriptor *descriptor;
    s32 index;

    if (data != 0) {
        state->data = data;
        state->frame = 0;
        state->frameFraction = 0;
        state->frameCount = *(u32 *)((u8 *)data + SCENE_ANIMATION_RESOURCE_FRAME_COUNT_OFFSET);
        state->objectCount = *(u32 *)((u8 *)data + SCENE_ANIMATION_RESOURCE_OBJECT_COUNT_OFFSET);
        descriptor = (SceneAnimationSlotDescriptor *)((u8 *)data +
                                                      SCENE_ANIMATION_RESOURCE_DESCRIPTORS_OFFSET);
        animation = (ScenePlaylistAnimationPrefixCandidate *)state;
        for (index = SCENE_PLAYLIST_SLOT_COUNT - 1; index >= 0; index--) {
            animation->slots[index].active = 0;
        }
        for (index = 0; (u32)index < state->objectCount; index++) {
            AssignSceneAnimationSlot(state, descriptor, (u8 *)data);
            descriptor++;
        }
    }
}
