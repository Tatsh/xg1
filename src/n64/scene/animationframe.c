#include <stddef.h>

#include "n64/scene/orderedanimation.h"

static __inline__ u32 MinFrame(u32 a, u32 b) {
    if (b >= a) {
        return a;
    }
    return b;
}

static __inline__ void SortSlots(SceneAnimationSlot **visible, s32 visibleCount) {
    SceneAnimationSlot *first, *second;
    s32 index, sorted;
    do {
        sorted = 1;
        for (index = 0; index < visibleCount - 1; index++) {
            first = visible[index];
            second = visible[index + 1];
            if (first->kind > second->kind) {
                visible[index] = second;
                visible[index + 1] = first;
                sorted = 0;
            }
        }
    } while (!sorted);
}

void UpdateAndDrawSceneAnimationSlots(SceneAnimationState *state) {
    SceneAnimationSlot *visible[SCENE_PLAYLIST_SLOT_COUNT];
    SceneAnimationSlot *target = 0;
    u32 *frame;
    SceneAnimationSlot *slot;
    s32 visibleCount = 0;
    s32 index;
    s32 search;
    u32 slotOffset;
    s32 targetKind = ORDERED_ANIMATION_TARGET_KIND;

    frame = &state->frame;
    for (index = 0; index < SCENE_PLAYLIST_SLOT_COUNT; index++) {
        slotOffset = index * sizeof(SceneAnimationSlot);
        if (((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].active) {
            if (((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].kind ==
                SCENE_PLAYLIST_CAMERA_KIND) {
                for (search = 0; search < SCENE_PLAYLIST_SLOT_COUNT; search++) {
                    if (((ScenePlaylistAnimationPrefixCandidate *)state)->slots[search].active &&
                        ((ScenePlaylistAnimationPrefixCandidate *)state)->slots[search].kind ==
                            targetKind) {
                        target = &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[search];
                        break;
                    }
                }
            } else {
                target = 0;
            }

            slot = (SceneAnimationSlot *)((u8 *)state +
                                          (slotOffset +
                                           offsetof(ScenePlaylistAnimationPrefixCandidate, slots)));
            UpdateSceneAnimationSlotOrientation(slot,
                                                target,
                                                *frame,
                                                MinFrame(state->frame + 1, state->frameCount - 1),
                                                state->frameFraction);
            if (((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index].orientationEnabled) {
                visible[visibleCount++] =
                    &((ScenePlaylistAnimationPrefixCandidate *)state)->slots[index];
            }
        }
    }
    if (visibleCount > 0) {
        SortSlots(visible, visibleCount);
        RenderOrderedSceneAnimationSlots((SceneAnimationRenderState *)state, visible, visibleCount);
    }
}
