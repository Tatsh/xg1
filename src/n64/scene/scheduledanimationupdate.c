#include "n64/scene/scheduledanimationupdate.h"

#include "n64/scene/scene.h"
#include "n64/scene/scheduledanimationload.h"

enum {
    SCHEDULED_ANIMATION_EMISSION_FRAME = 5,
    SCHEDULED_ANIMATION_EMISSION_DURATION = 120,
    SCHEDULED_ANIMATION_VISIBILITY_GRACE = 3,
    SCHEDULED_ANIMATION_IDLE_PERIOD = 300
};

void UpdateScheduledSceneAnimationSequences(void) {
    s32 i;
    SceneAnimationState *state;

    for (i = 0; i < g_nScheduledSceneAnimationCount; i++) {
        if (g_anScheduledSceneAnimationPlaybackEnabled[i]) {
            if (g_apScheduledSceneAnimationDescriptors[i]->startupDelay > 0) {
                g_apScheduledSceneAnimationDescriptors[i]->startupDelay--;
            } else {
                AdvanceSceneAnimationState(&g_apScheduledSceneAnimationStates[i]->animation.state,
                                           0.5f);
                if (i < SCHEDULED_ANIMATION_EMITTER_COUNT &&
                    g_apScheduledSceneAnimationEmitters[i] &&
                    g_apScheduledSceneAnimationStates[i]->animation.state.frame ==
                        SCHEDULED_ANIMATION_EMISSION_FRAME) {
                    g_apScheduledSceneAnimationEmitters[i]->emissionFrames =
                        SCHEDULED_ANIMATION_EMISSION_DURATION;
                }
                state = &g_apScheduledSceneAnimationStates[i]->animation.state;
                if (state->frame >= state->frameCount - 1) {
                    switch (g_apScheduledSceneAnimationDescriptors[i]->playbackMode) {
                    case SCHEDULED_ANIMATION_HOLD_FRAME:
                        break;
                    case SCHEDULED_ANIMATION_LOOP:
                        SeekSceneAnimationFrame(state, 0, SCENE_ANIMATION_REBUILD_SLOTS);
                        break;
                    case SCHEDULED_ANIMATION_STOP:
                        g_anScheduledSceneAnimationPlaybackEnabled[i] = 0;
                        SeekSceneAnimationFrame(
                            &g_apScheduledSceneAnimationStates[i]->animation.state,
                            0,
                            SCENE_ANIMATION_REBUILD_SLOTS);
                        break;
                    }
                }
            }
            g_anScheduledSceneAnimationLastUpdateTick[i] = g_nSimulationTick;
        } else if (g_anScheduledSceneAnimationLastVisibleTick[i] >=
                   g_nSimulationTick - SCHEDULED_ANIMATION_VISIBILITY_GRACE) {
            if (g_anScheduledSceneAnimationLastUpdateTick[i] <
                g_nSimulationTick - SCHEDULED_ANIMATION_IDLE_PERIOD) {
                g_anScheduledSceneAnimationPlaybackEnabled[i] = 1;
            }
            g_anScheduledSceneAnimationLastUpdateTick[i] = g_nSimulationTick;
        }
    }
}
