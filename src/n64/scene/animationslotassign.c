#include "common/animationinit.h"
#include "n64/audio/playlistsound.h"
#include "n64/scene/animationbound.h"
#include "n64/scene/scenehooks.h"

enum { SCENE_ANIMATION_SLOT_REUSE_DELAY = 9 };

void AssignSceneAnimationSlot(SceneAnimationState *state,
                              SceneAnimationSlotDescriptor *descriptor,
                              u8 *resourceBase) {
    s32 index;
    s32 kind;

    for (index = 0; index < SCENE_PLAYLIST_SLOT_COUNT; index++) {
        if (!((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].active) {
            kind = ((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].kind;
            if (kind == descriptor->kind) {
                SkipSceneAnimationSlotReuseCleanup(
                    kind, &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index], 0);
                InitializeSceneAnimationSlot(
                    &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index],
                    descriptor,
                    resourceBase,
                    state->frameCount);
                CreateSceneAnimationBoundObject(
                    descriptor->kind,
                    &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index],
                    0);
                return;
            }
        }
    }
    for (index = 0; index < SCENE_PLAYLIST_SLOT_COUNT; index++) {
        if (!((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].active &&
            ((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].kind >= 0 &&
            ((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].inactiveFrames >=
                SCENE_ANIMATION_SLOT_REUSE_DELAY) {
            SkipSceneAnimationSlotReuseCleanup(
                descriptor->kind,
                &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index],
                1);
            InitializeSceneAnimationSlot(
                &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index],
                descriptor,
                resourceBase,
                state->frameCount);
            CreateSceneAnimationBoundObject(
                descriptor->kind,
                &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index],
                1);
            return;
        }
    }
    for (index = 0; index < SCENE_PLAYLIST_SLOT_COUNT; index++) {
        if (!((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].active &&
            ((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].kind < 0) {
            InitializeSceneAnimationSlot(
                &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index],
                descriptor,
                resourceBase,
                state->frameCount);
            CreateSceneAnimationBoundObject(
                descriptor->kind,
                &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index],
                1);
            return;
        }
    }
}
