#include <stddef.h>

#include "common/animationinit.h"
#include "n64/drafts/animationbound.h"
#include "n64/drafts/playlistsound.h"
#include "n64/scenehooks.h"

enum { SCENE_ANIMATION_SLOT_REUSE_DELAY = 9 };

void AssignSceneAnimationSlot(SceneAnimationState *state,
                              SceneAnimationSlotDescriptor *descriptor,
                              u8 *resourceBase) {
    SceneAnimationSlot *slot;
    ScenePlaylistAnimationPrefixCandidate *scan;
    u8 *cursor;
    s32 index;
    u32 offset;
    s32 kind;

    index = 0;
    offset = offsetof(ScenePlaylistAnimationPrefixCandidate, slots);
    cursor = (u8 *)state;
    do {
        scan = (ScenePlaylistAnimationPrefixCandidate *)cursor;
        if (!scan->slots[0].active) {
            kind = scan->slots[0].kind;
            if (kind == descriptor->kind) {
                slot = (SceneAnimationSlot *)((u8 *)state + offset);
                SkipSceneAnimationSlotReuseCleanup(kind, slot, 0);
                InitializeSceneAnimationSlot(slot, descriptor, resourceBase, state->frameCount);
                CreateSceneAnimationBoundObject(descriptor->kind, slot, 0);
                return;
            }
        }
        offset += sizeof(SceneAnimationSlot);
        index++;
        cursor += sizeof(SceneAnimationSlot);
    } while (index < SCENE_PLAYLIST_SLOT_COUNT);

    index = 0;
    offset = offsetof(ScenePlaylistAnimationPrefixCandidate, slots);
    cursor = (u8 *)state;
    do {
        scan = (ScenePlaylistAnimationPrefixCandidate *)cursor;
        if (!scan->slots[0].active && scan->slots[0].kind >= 0 &&
            scan->slots[0].inactiveFrames >= SCENE_ANIMATION_SLOT_REUSE_DELAY) {
            kind = descriptor->kind;
            slot = (SceneAnimationSlot *)((u8 *)state + offset);
            SkipSceneAnimationSlotReuseCleanup(kind, slot, 1);
            InitializeSceneAnimationSlot(slot, descriptor, resourceBase, state->frameCount);
            CreateSceneAnimationBoundObject(descriptor->kind, slot, 1);
            return;
        }
        offset += sizeof(SceneAnimationSlot);
        index++;
        cursor += sizeof(SceneAnimationSlot);
    } while (index < SCENE_PLAYLIST_SLOT_COUNT);

    index = 0;
    offset = offsetof(ScenePlaylistAnimationPrefixCandidate, slots);
    cursor = (u8 *)state;
    do {
        scan = (ScenePlaylistAnimationPrefixCandidate *)cursor;
        if (!scan->slots[0].active && scan->slots[0].kind < 0) {
            slot = (SceneAnimationSlot *)((u8 *)state + offset);
            InitializeSceneAnimationSlot(slot, descriptor, resourceBase, state->frameCount);
            CreateSceneAnimationBoundObject(descriptor->kind, slot, 1);
            return;
        }
        offset += sizeof(SceneAnimationSlot);
        index++;
        cursor += sizeof(SceneAnimationSlot);
    } while (index < SCENE_PLAYLIST_SLOT_COUNT);
}
