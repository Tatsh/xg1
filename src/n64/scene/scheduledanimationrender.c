#include "n64/scene/scheduledanimationrender.h"

#include "n64/scene/animationmodel.h"
#include "n64/scene/scene.h"
#include "n64/scene/scheduledanimationload.h"

void RenderAndActivateScheduledSceneAnimations(RaceViewportCameraCandidate *camera) {
    s32 i;
    s32 lap;
    f32 x, y, z;
    f32 distance;
    ScheduledSceneAnimationRecord *record;
    SceneAnimationRenderState *state;

    g_pSceneAnimationViewContext = (RacerCameraState *)camera;
    for (i = 0; i < g_nScheduledSceneAnimationCount; i++) {
        record = g_apScheduledSceneAnimationDescriptors[i];
        x = camera->view.eyePosition[0] + record->origin[0];
        y = camera->view.eyePosition[1] + record->origin[1];
        z = camera->view.eyePosition[2] + record->origin[2];
        if (g_anScheduledSceneAnimationPlaybackEnabled[i]) {
            g_nSceneAnimationWorldCoordinatesEnabled = 1;
            g_flSceneAnimationCameraOffsetX = x;
            g_flSceneAnimationCameraOffsetY = y;
            g_flSceneAnimationCameraOffsetZ = z;
            g_flSceneAnimationMaximumModelDistance =
                (f32)camera->farClipDistance + SCHEDULED_ANIMATION_RENDER_DISTANCE_MARGIN;
            UpdateAndDrawSceneAnimationSlots(
                &g_apScheduledSceneAnimationStates[i]->animation.state);
            g_nSceneAnimationWorldCoordinatesEnabled = 0;
            g_anScheduledSceneAnimationLastVisibleTick[i] = g_nSimulationTick;
        } else {
            lap = camera->racer->trackProbe.path.progress >> 16;
            if (lap < 1) {
                lap = 1;
            }
            if ((record->lapMask >> (lap - 1)) & 1) {
                state = g_apScheduledSceneAnimationStates[i];
                distance = (f32)camera->farClipDistance * record->visibilityDistanceScale;
                x = (f64)x - state->animation.slots[0].position[0];
                y = -state->animation.slots[0].position[2] - (f64)y;
                z = (f64)z - state->animation.slots[0].position[1];
                if (x * x + y * y + z * z < distance * distance) {
                    g_anScheduledSceneAnimationLastVisibleTick[i] = g_nSimulationTick;
                }
            }
        }
    }
}
