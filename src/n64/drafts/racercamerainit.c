#include "n64/drafts/pathresolve.h"
#include "n64/drafts/raceinit.h"
#include "n64/drafts/racerreset.h"

void InitializeRacerCamera(RaceViewportCameraCandidate *camera, RacerPhysicsStateCandidate *racer) {
    s32 index;
    f32 position[3];
    f32 up[3];
    u32 initialX, initialY, initialZ;

    camera->fogStart = RACER_CAMERA_INITIAL_FOG_START;
    camera->farClipDistance = RACER_CAMERA_INITIAL_FAR_CLIP;
    camera->view.upVector[0] = 0.0f;
    camera->view.upVector[2] = 0.0f;
    camera->fogPlaneIndex = RACER_CAMERA_INITIAL_FOG_PLANE;
    camera->racer = racer;
    camera->view.eyePosition[0] = g_flInitialRacerCameraEyeX;
    camera->view.eyePosition[1] = g_flInitialRacerCameraEyeY;
    camera->view.eyePosition[2] = g_flInitialRacerCameraEyeZ;
    camera->view.targetPosition[0] = g_flInitialRacerCameraEyeX;
    camera->view.targetPosition[1] = g_flInitialRacerCameraTargetY;
    camera->view.targetPosition[2] = g_flInitialRacerCameraTargetZ;
    camera->view.upVector[1] = g_flInitialRacerCameraUpY;
    racer->camera = &camera->view;

    for (index = 0; index < RACER_CAMERA_LABEL_CAPACITY; index++) {
        camera->racerLabelInView[index] = 0;
        camera->racerLabelNear[index] = 0;
        camera->racerLabelVisibleTicks[index] = 0;
        camera->racerLabelHiddenTicks[index] = 0;
        camera->racerLabelOpacity[index] = 0;
    }

    camera->trackedFlashIdentifier = RACER_CAMERA_NO_TRACKED_FLASH;
    camera->fogWhiteness = 0;
    camera->speedFieldOfViewScale = 0.0f;
    camera->eyeVelocity[0] = 0.0f;
    camera->eyeVelocity[1] = 0.0f;
    camera->eyeVelocity[2] = 0.0f;
    camera->turnIndicatorOpacity = RACER_CAMERA_INITIAL_TURN_OPACITY;
    camera->trackedFlashDistanceSquared = g_flInitialRacerCameraFlashDistanceSquared;

    position[0] = camera->view.eyePosition[0];
    position[1] = camera->view.eyePosition[1];
    position[2] = camera->view.eyePosition[2];
    camera->pathTracking.nodeIndices[0] =
        FindClosestTrackPathNode(position[0], position[1], position[2]);
    camera->pathTracking.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    /* Preserve the original float bit patterns when copying the initial position. */
    initialX = ((u32 *)position)[0];
    initialY = ((u32 *)position)[1];
    initialZ = ((u32 *)position)[2];
    ((u32 *)camera->pathTracking.initialPosition)[0] = initialX;
    ((u32 *)camera->pathTracking.initialPosition)[1] = initialY;
    ((u32 *)camera->pathTracking.initialPosition)[2] = initialZ;
    camera->pathTracking.activeSample = 0;
    camera->pathTracking.progress = 0;
    camera->pathTracking.transitionNodeIndex = PATH_PROBE_MISSING_NODE;
    camera->pathTracking.sampleDirections[0][0] = 0.0f;
    camera->pathTracking.sampleDirections[0][1] = 0.0f;
    camera->pathTracking.sampleLateralDirections[0][1] = 0.0f;
    camera->pathTracking.sampleLateralDirections[0][2] = 0.0f;
    camera->pathTracking.sampleDirections[0][2] = g_flInitialRacerCameraPathForwardZ;
    camera->pathTracking.sampleLateralDirections[0][0] = g_flInitialRacerCameraPathLateralX;
    ResolveTrackPathProbeBranches(&camera->pathTracking, position, up);
    UpdateRacerFollowCamera(&camera->view, RACER_CAMERA_RESET_FOLLOW);
}
