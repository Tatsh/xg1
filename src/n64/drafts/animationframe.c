#include <stddef.h>

#include "n64/drafts/orderedanimation.h"

void UpdateAndDrawSceneAnimationSlots(SceneAnimationState *state) {
    SceneAnimationSlot *visible[SCENE_PLAYLIST_SLOT_COUNT];
    SceneAnimationSlot *slot;
    SceneAnimationSlot *target = 0;
    SceneAnimationSlot *temporary;
    SceneAnimationSlot *first;
    SceneAnimationSlot *second;
    u8 *cursor = (u8 *)state;
    u32 nextFrame;
    s32 visibleCount = 0;
    s32 index;
    s32 search;
    s32 sorted;
    s32 slotOffset = 0;
    s32 callOffset = offsetof(ScenePlaylistAnimationPrefixCandidate, slots);

    do {
        slot =
            (SceneAnimationSlot *)(cursor + offsetof(ScenePlaylistAnimationPrefixCandidate, slots));
        if (slot->active) {
            if (slot->kind == SCENE_PLAYLIST_CAMERA_KIND) {
                for (search = 0; search < SCENE_PLAYLIST_SLOT_COUNT; search++) {
                    if (((SceneAnimationRenderState *)state)->animation.slots[search].active &&
                        ((SceneAnimationRenderState *)state)->animation.slots[search].kind ==
                            ORDERED_ANIMATION_TARGET_KIND) {
                        target = &((SceneAnimationRenderState *)state)->animation.slots[search];
                        break;
                    }
                }
            } else {
                target = 0;
            }
            nextFrame = state->frameCount - 1;
            if (nextFrame >= state->frame + 1) {
                nextFrame = state->frame + 1;
            }
            UpdateSceneAnimationSlotOrientation((SceneAnimationSlot *)((u8 *)state + callOffset),
                                                target,
                                                state->frame,
                                                nextFrame,
                                                state->frameFraction);
            if (slot->orientationEnabled) {
                visible[visibleCount++] =
                    (SceneAnimationSlot *)((u8 *)state + slotOffset +
                                           offsetof(ScenePlaylistAnimationPrefixCandidate, slots));
            }
        }
        cursor += sizeof(SceneAnimationSlot);
        slotOffset += sizeof(SceneAnimationSlot);
        callOffset += sizeof(SceneAnimationSlot);
    } while ((s32)cursor <
             (s32)((u8 *)state + SCENE_PLAYLIST_SLOT_COUNT * sizeof(SceneAnimationSlot)));
    if (visibleCount <= 0) {
        return;
    }
    do {
        sorted = 1;
        for (index = 0; index < visibleCount - 1; index++) {
            first = visible[index];
            second = visible[index + 1];
            if (first->kind > second->kind) {
                temporary = first;
                visible[index] = second;
                visible[index + 1] = temporary;
                sorted = 0;
            }
        }
    } while (!sorted);
    RenderOrderedSceneAnimationSlots((SceneAnimationRenderState *)state, visible, visibleCount);
}
