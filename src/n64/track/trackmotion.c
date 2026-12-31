#include "n64/track/trackmotion.h"

void IntegrateRacerTrackConstrainedMotion(RacerPhysicsStateCandidate *racer) {
    f32 pathUp[3];
    TrackMotionVector previousVelocity;
    f32 separation[3];
    /* The original frame reserves another vector slot after separation. */
    f32 unusedVector[3];
    s32 activeSample;
    f32 projection;
    TrackPathProbeCandidate *path;

    previousVelocity = *(TrackMotionVector *)racer->previousVelocity;
    path = &racer->trackProbe.path;
    ResolveTrackPathProbeBranches(path, racer->chassisEndpoints[1], pathUp);
    activeSample = racer->trackProbe.path.activeSample;
    if (g_nRacerMovementMode) {
        racer->previousVelocity[0] +=
            racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][0] *
            racer->chaseLongitudinalCorrection;
        racer->previousVelocity[1] +=
            racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][1] *
            racer->chaseLongitudinalCorrection;
        racer->previousVelocity[2] +=
            racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][2] *
            racer->chaseLongitudinalCorrection;
        racer->previousVelocity[0] +=
            racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample][0] *
            racer->chaseLateralCorrection;
        racer->previousVelocity[1] +=
            racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample][1] *
            racer->chaseLateralCorrection;
        racer->previousVelocity[2] +=
            racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample][2] *
            racer->chaseLateralCorrection;
    }
    racer->previousVelocity[0] *= TRACK_MOTION_VELOCITY_MEMORY;
    racer->previousVelocity[1] *= TRACK_MOTION_VELOCITY_MEMORY;
    racer->previousVelocity[2] *= TRACK_MOTION_VELOCITY_MEMORY;
    racer->previousVelocity[0] += pathUp[0];
    racer->previousVelocity[1] += pathUp[1];
    racer->previousVelocity[2] += pathUp[2];
    projection = DotProduct3(racer->previousVelocity, path->sampleLateralDirections[activeSample]);
    racer->previousVelocity[0] -=
        path->sampleLateralDirections[activeSample][0] * projection * TRACK_MOTION_LATERAL_DAMPING;
    racer->previousVelocity[1] -=
        path->sampleLateralDirections[activeSample][1] * projection * TRACK_MOTION_LATERAL_DAMPING;
    racer->previousVelocity[2] -=
        path->sampleLateralDirections[activeSample][2] * projection * TRACK_MOTION_LATERAL_DAMPING;
    if (racer->rearTrackContact.kind != TRACK_MOTION_NO_CONTACT) {
        projection = DotProduct3(racer->previousVelocity, path->sampleDirections[activeSample]) *
                     TRACK_MOTION_LONGITUDINAL_DAMPING;
        racer->previousVelocity[0] -= path->sampleDirections[activeSample][0] * projection;
        racer->previousVelocity[1] -= path->sampleDirections[activeSample][1] * projection;
        racer->previousVelocity[2] -= path->sampleDirections[activeSample][2] * projection;
    }
    racer->chassisEndpoints[1][0] += racer->previousVelocity[0];
    racer->chassisEndpoints[1][1] += racer->previousVelocity[1];
    racer->chassisEndpoints[1][2] += racer->previousVelocity[2];
    RunActiveTrackMovementProbe(racer->lastRearProbePosition,
                                racer->chassisEndpoints[1],
                                (s32)racer->pModelRoot->rearRenderHeight,
                                &racer->rearTrackContact);
    racer->previousVelocity[0] = racer->chassisEndpoints[1][0] - racer->lastRearProbePosition[0];
    racer->previousVelocity[1] = racer->chassisEndpoints[1][1] - racer->lastRearProbePosition[1];
    racer->previousVelocity[2] = racer->chassisEndpoints[1][2] - racer->lastRearProbePosition[2];
    *(TrackMotionVector *)racer->lastRearProbePosition =
        *(TrackMotionVector *)racer->chassisEndpoints[1];
    racer->frontContactFrames = 0;
    racer->rearContactFrames = 0;
    racer->frontTrackContact.kind = TRACK_MOTION_NO_CONTACT;
    racer->chassisEndpoints[0][0] =
        racer->chassisEndpoints[1][0] +
        racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][0] *
            racer->collisionExtent;
    racer->chassisEndpoints[0][1] =
        racer->chassisEndpoints[1][1] +
        racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][1] *
            racer->collisionExtent;
    racer->chassisEndpoints[0][2] =
        racer->chassisEndpoints[1][2] +
        racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][2] *
            racer->collisionExtent;
    CrossProductWithXAxisFallback(
        racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample],
        racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample],
        racer->upVector);
    NormalizeVectorComponentsUnchecked(
        &racer->upVector[0], &racer->upVector[1], &racer->upVector[2]);
    racer->upVector[0] = -racer->upVector[0];
    racer->upVector[1] = -racer->upVector[1];
    racer->upVector[2] = -racer->upVector[2];
    racer->position[0] =
        racer->chassisEndpoints[1][0] +
        racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][0] *
            TRACK_MOTION_RENDER_POSITION_OFFSET;
    racer->position[1] =
        racer->chassisEndpoints[1][1] +
        racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][1] *
            TRACK_MOTION_RENDER_POSITION_OFFSET;
    racer->position[2] =
        racer->chassisEndpoints[1][2] +
        racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample][2] *
            TRACK_MOTION_RENDER_POSITION_OFFSET;
    racer->weaponAimDirection[0] = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
    racer->weaponAimDirection[1] = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
    racer->weaponAimDirection[2] = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
    NormalizeVectorComponentsUnchecked(&racer->weaponAimDirection[0],
                                       &racer->weaponAimDirection[1],
                                       &racer->weaponAimDirection[2]);
    *(TrackMotionVector *)racer->secondaryChassisPoints[1] =
        *(TrackMotionVector *)racer->chassisEndpoints[1];
    *(TrackMotionVector *)racer->secondaryChassisPoints[0] =
        *(TrackMotionVector *)racer->chassisEndpoints[0];
    separation[0] =
        racer->chassisEndpoints[1][0] - g_adRacerPhysicsStates[0].chassisEndpoints[1][0];
    separation[1] =
        racer->chassisEndpoints[1][1] - g_adRacerPhysicsStates[0].chassisEndpoints[1][1];
    separation[2] =
        racer->chassisEndpoints[1][2] - g_adRacerPhysicsStates[0].chassisEndpoints[1][2];
    DotProduct3(separation, g_adRacerPhysicsStates[0].weaponAimDirection);
    if (racer->health < TRACK_MOTION_DEFEAT_HEALTH) {
        CreateAreaExplosionWithDebris(racer->chassisEndpoints[1],
                                      (f32 *)&racer->gravity,
                                      TRACK_MOTION_EXPLOSION_EXCLUDED_MASK,
                                      TRACK_MOTION_EXPLOSION_KIND);
        g_adRacerPhysicsStates[0].score++;
        racer->chaseFormation->defeatedCount++;
        OffsetRacerAwayFromTrackSurface(racer);
    } else if (racer->trackProbe.path.progress <
                   g_adRacerPhysicsStates[0].trackProbe.path.progress ||
               racer->rearTrackContact.kind == TRACK_MOTION_FORCE_DETACH_CONTACT) {
        CreateAreaExplosionWithDebris(racer->chassisEndpoints[1],
                                      (f32 *)&racer->gravity,
                                      TRACK_MOTION_EXPLOSION_EXCLUDED_MASK,
                                      TRACK_MOTION_EXPLOSION_KIND);
        OffsetRacerAwayFromTrackSurface(racer);
    }
    previousVelocity.values[0] -= racer->previousVelocity[0];
    previousVelocity.values[1] -= racer->previousVelocity[1];
    previousVelocity.values[2] -= racer->previousVelocity[2];
    projection = DotProduct3(previousVelocity.values, racer->upVector);
    previousVelocity.values[0] -= racer->upVector[0] * projection;
    previousVelocity.values[1] -= racer->upVector[1] * projection;
    previousVelocity.values[2] -= racer->upVector[2] * projection;
    projection =
        DotProduct3(previousVelocity.values,
                    racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample]);
    racer->upVector[0] +=
        racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample][0] *
        projection;
    racer->upVector[1] +=
        racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample][1] *
        projection;
    racer->upVector[2] +=
        racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample][2] *
        projection;
    NormalizeVectorComponentsUnchecked(
        &racer->upVector[0], &racer->upVector[1], &racer->upVector[2]);
    if (racer->rearTrackContact.velocityCorrection[0] == 0 &&
        racer->rearTrackContact.velocityCorrection[1] == 0 &&
        racer->rearTrackContact.velocityCorrection[2] == 0) {
        racer->rearTrackContact.kind = TRACK_MOTION_NO_CONTACT;
    }
}
