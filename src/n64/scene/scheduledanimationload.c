#include "n64/scene/scheduledanimationload.h"

#include "common/memory.h"
#include "n64/audio/spatialsound.h"
#include "n64/scene/animationmodel.h"
#include "n64/scene/scene.h"

void LoadScheduledSceneAnimationSequences(s32 trackIndex) {
    ScheduledSceneAnimationRecord *record;
    LitTrackParticleEmitterRecord emitter;
    SceneAnimationRenderState **states;
    ScheduledSceneAnimationRecord **descriptors;
    SceneAnimationRenderState *allocated;
    s32 *count = &g_nScheduledSceneAnimationCount;
    SceneAnimationSlot *slot;
    s32 slotIndex;
    s32 index;
    s32 destination;

    *count = 0;
    g_apScheduledSceneAnimationEmitters[0] = 0;
    g_apScheduledSceneAnimationEmitters[1] = 0;
    if ((u32)trackIndex >= SCHEDULED_ANIMATION_TRACK_COUNT) {
        return;
    }
    record = LoadScenePresentationResources(trackIndex + SCHEDULED_ANIMATION_RESOURCE_OFFSET);
    if (!record || !record->data) {
        return;
    }
    states = g_apScheduledSceneAnimationStates;
    descriptors = g_apScheduledSceneAnimationDescriptors;
    do {
        if (*count >= SCHEDULED_ANIMATION_LIMIT) {
            return;
        }
        if (g_nActiveRaceViewportCount <= record->maximumViewportCount) {
            allocated = AllocateMainResourceArena(sizeof(SceneAnimationRenderState));
            destination = *count;
            states[destination] = allocated;
            descriptors[destination] = record;
            ResetSceneAnimationState(&states[destination]->animation.state);
            InitializeSceneAnimationState(record->data, &states[*count]->animation.state);
            index = *count;
            g_anScheduledSceneAnimationPlaybackEnabled[index] =
                record->playbackMode == SCHEDULED_ANIMATION_LOOP;
            g_anScheduledSceneAnimationLastVisibleTick[index] = SCHEDULED_ANIMATION_UNOBSERVED_TICK;
            g_anScheduledSceneAnimationLastUpdateTick[index] = SCHEDULED_ANIMATION_UNOBSERVED_TICK;
            if (trackIndex == SCHEDULED_ANIMATION_EMITTER_TRACK) {
                if (index < SCHEDULED_ANIMATION_EMITTER_COUNT) {
                    emitter = g_adScheduledAnimationEmitterTemplate;
                    for (slotIndex = 0; slotIndex < SCENE_PLAYLIST_SLOT_COUNT; slotIndex++) {
                        if (states[*count]->animation.slots[slotIndex].active &&
                            states[*count]->animation.slots[slotIndex].kind ==
                                SCENE_MODEL_SPINNING_UP_KIND) {
                            break;
                        }
                    }
                    slot = &states[*count]->animation.slots[slotIndex];
                    /* The ROM selects the descriptor with the discovered slot index. */
                    emitter.position[0] =
                        (s32)(slot->position[0] - descriptors[slotIndex]->origin[0]);
                    emitter.position[1] =
                        (s32)(-slot->position[2] - descriptors[slotIndex]->origin[1]);
                    emitter.position[2] =
                        (s32)(slot->position[1] - descriptors[slotIndex]->origin[2]);
                    emitter.launchVelocity[0] =
                        (s32)(slot->forward[0] * g_dScheduledAnimationEmitterVelocityScale);
                    emitter.launchVelocity[1] =
                        (s32)(-slot->forward[2] * g_dScheduledAnimationEmitterVelocityScale);
                    emitter.launchVelocity[2] =
                        (s32)(slot->forward[1] * g_dScheduledAnimationEmitterVelocityScale);
                    emitter.position[0] =
                        (s32)((f64)emitter.position[0] +
                              slot->forward[0] * g_dScheduledAnimationEmitterForwardOffset);
                    emitter.position[1] =
                        (s32)((f64)emitter.position[1] -
                              slot->forward[2] * g_dScheduledAnimationEmitterForwardOffset);
                    emitter.position[2] =
                        (s32)((f64)emitter.position[2] +
                              slot->forward[1] * g_dScheduledAnimationEmitterForwardOffset);
                    CreateLitTrackParticleEmitter(&emitter, 0);
                    g_apScheduledSceneAnimationEmitters[*count] =
                        (LitTrackParticleEmitter *)g_pLastAllocatedSceneObject;
                }
            }
            (*count)++;
        }
        record++;
    } while (record->data);
}
