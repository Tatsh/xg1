#include "n64/race/racerreset.h"

#include "common/libultra/include/memory.h"
#include "n64/effect/racershadow.h"
#include "n64/race/raceconfiguration.h"

enum {
    RACER_RESET_MISSING = -1,
    RACER_RESET_HUMAN_BOOSTS = 3,
    RACER_RESET_AI_BOOSTS = 6,
    RACER_RESET_LAP_TIMES = 5,
    RACER_RESET_AI_FIRE_TICKS = 720
};

#define RACER_RESET_UP_Y 1.0f
#define RACER_RESET_MIDPOINT_WEIGHT 0.5f
#define RACER_RESET_GRAVITY_Y (-0.7f)
#define RACER_RESET_PATH_FORWARD_Z 1.0f
#define RACER_RESET_PATH_SIDE_X (-1.0f)
#define RACER_RESET_FULL_RESOURCE 100.0f
#define RACER_RESET_AIM_Z 1.0f

void InitializeRacerRaceState(RacerPhysicsStateCandidate *racer,
                              f32 direction[3],
                              f32 position[3],
                              s32 findClosestNode) {
    u32 rotation[16];
    f32 gravity[3];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 length;
    RacerPhysicsModelCandidate *model;
    TrackPathProbeCandidate *path;
    f32 *rearPosition;
    s32 firstNode;
    s32 i;

    model = racer->pModelRoot;
    if (model) {
        guAlign(rotation, 0.0f, direction[0], direction[1], direction[2]);
        guMtxXFML(rotation,
                  model->chassisOrigins[0][0],
                  model->chassisOrigins[0][1],
                  model->chassisOrigins[0][2],
                  &offsetX,
                  &offsetY,
                  &offsetZ);
        racer->chassisEndpoints[0][0] = position[0] + offsetX;
        racer->chassisEndpoints[0][1] = position[1] + offsetY;
        racer->chassisEndpoints[0][2] = position[2] + offsetZ;
        guMtxXFML(rotation,
                  model->chassisOrigins[1][0],
                  model->chassisOrigins[1][1],
                  model->chassisOrigins[1][2],
                  &offsetX,
                  &offsetY,
                  &offsetZ);
        racer->chassisEndpoints[1][0] = position[0] + offsetX;
        racer->chassisEndpoints[1][1] = position[1] + offsetY;
        racer->chassisEndpoints[1][2] = position[2] + offsetZ;
        racer->upVector[0] = 0.0f;
        racer->upVector[2] = 0.0f;
        racer->upVectorOffset[0] = 0.0f;
        racer->upVectorOffset[1] = 0.0f;
        racer->upVectorOffset[2] = 0.0f;
        racer->upVector[1] = RACER_RESET_UP_Y;
        offsetX = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        offsetY = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        offsetZ = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        racer->forwardDirection[0] = offsetX;
        racer->forwardDirection[1] = offsetY;
        racer->forwardDirection[2] = offsetZ;
        length = __builtin_sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
        racer->collisionExtent = length;
        racer->forwardDirection[0] /= racer->collisionExtent;
        racer->forwardDirection[1] /= racer->collisionExtent;
        racer->forwardDirection[2] /= racer->collisionExtent;
        racer->velocity[0] = 0.0f;
        racer->velocity[1] = 0.0f;
        racer->velocity[2] = 0.0f;
        racer->previousVelocity[0] = 0.0f;
        racer->previousVelocity[1] = 0.0f;
        racer->previousVelocity[2] = 0.0f;
        memcpy(
            racer->secondaryChassisPoints[0], racer->chassisEndpoints[0], sizeof(racer->velocity));
        memcpy(
            racer->secondaryChassisPoints[1], racer->chassisEndpoints[1], sizeof(racer->velocity));
        memcpy(racer->secondaryPointVelocities[0], racer->velocity, sizeof(racer->velocity));
        memcpy(
            racer->secondaryPointVelocities[1], racer->previousVelocity, sizeof(racer->velocity));
        memcpy(racer->lastFrontProbePosition, racer->chassisEndpoints[0], sizeof(racer->velocity));
        memcpy(racer->lastRearProbePosition, racer->chassisEndpoints[1], sizeof(racer->velocity));
        racer->position[0] = racer->chassisEndpoints[1][0] +
                             (racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0]) *
                                 RACER_RESET_MIDPOINT_WEIGHT;
        racer->position[1] = racer->chassisEndpoints[1][1] +
                             (racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1]) *
                                 RACER_RESET_MIDPOINT_WEIGHT;
        racer->position[2] = racer->chassisEndpoints[1][2] +
                             (racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2]) *
                                 RACER_RESET_MIDPOINT_WEIGHT;
        racer->trackProbe.aiPassSide = 0;
        racer->forwardSpeed = 0.0f;
        racer->unrecoveredSizeState[0] = 0.0f;
        racer->unrecoveredSizeState[1] = 0.0f;
        racer->unrecoveredSizeState[2] = 0.0f;
        racer->unrecoveredSecondProbeState[0] = 0;
        if (g_sLiveGameSave.selectedRaceMode == RACE_CONFIGURATION_ATTRACT) {
            racer->cameraMode = (g_nDemoRaceSequenceIndex & 1) + 1;
        } else {
            racer->cameraMode = 0;
        }
        InitializeSevenDirectionalLights(&racer->lighting.lightSets[0]);
        InitializeSevenDirectionalLights(&racer->lighting.lightSets[1]);
        racer->lighting.ambientPlaneIndex = 1;
        racer->lighting.frameParity = 0;
        racer->lighting.lightCounts[0] = NUMLIGHTS_7;
        racer->lighting.lightCounts[1] = NUMLIGHTS_7;
        racer->gravity.unrecoveredLightingTail[0] = 1;
        racer->gravity.acceleration[0] = 0;
        racer->gravity.acceleration[1] = RACER_RESET_GRAVITY_Y;
        racer->gravity.acceleration[2] = 0;
        rearPosition = racer->chassisEndpoints[1];
        path = &racer->trackProbe.path;
        if (findClosestNode) {
            firstNode = FindClosestTrackPathNode(rearPosition[0], rearPosition[1], rearPosition[2]);
        } else {
            firstNode = racer->trackProbe.path.nodeIndices[0];
        }
        path->nodeIndices[0] = firstNode;
        path->nodeIndices[1] = RACER_RESET_MISSING;
        memcpy(path->initialPosition, rearPosition, sizeof(racer->velocity));
        path->activeSample = 0;
        path->progress = 0;
        path->transitionNodeIndex = RACER_RESET_MISSING;
        path->sampleDirections[0][0] = 0;
        path->sampleDirections[0][1] = 0;
        path->sampleLateralDirections[0][1] = 0;
        path->sampleLateralDirections[0][2] = 0;
        path->sampleDirections[0][2] = RACER_RESET_PATH_FORWARD_Z;
        path->sampleLateralDirections[0][0] = RACER_RESET_PATH_SIDE_X;
        ResolveTrackPathProbeBranches(&racer->trackProbe.path, racer->chassisEndpoints[1], gravity);
        racer->finishState = 0;
        racer->finishLapTicks = RACER_RESET_MISSING;
        racer->inputEffectFrames = 0;
        InterpolateTrackAmbientColorAtPosition(&racer->lighting,
                                               racer->chassisEndpoints[1][0],
                                               racer->chassisEndpoints[1][1],
                                               racer->chassisEndpoints[1][2],
                                               racer);
        racer->boostStrength = 0;
        if (racer->controlMode == RACER_CONTROL_AI) {
            racer->availableBoostCharges = RACER_RESET_AI_BOOSTS;
            racer->boostTimerCount = RACER_RESET_AI_BOOSTS;
        } else {
            racer->availableBoostCharges = RACER_RESET_HUMAN_BOOSTS;
            racer->boostTimerCount = RACER_RESET_HUMAN_BOOSTS;
        }
        for (i = 0; i < racer->boostTimerCount; i++) {
            racer->boostTimers[i] = RACER_RESET_MISSING;
        }
        racer->lastLapStartTick = RACER_RESET_MISSING;
        racer->lapCrossingBalance = 0;
        racer->lastLapTicks = RACER_RESET_MISSING;
        for (i = 0; i < RACER_RESET_LAP_TIMES; i++) {
            racer->lapTicks[i] = RACER_RESET_MISSING;
        }
        racer->score = 0;
        racer->raceEventFlags = 0;
        racer->lastScoreDropTick = 0;
        racer->overtakeCount = 0;
        racer->primaryWeaponType = racer->vehicleParameters->primaryWeaponType;
        racer->weaponEnergy = RACER_RESET_FULL_RESOURCE;
        racer->primaryWeaponBarrelSide = 0;
        racer->weaponFireEvent = 0;
        racer->nPendingWeapon = RACER_RESET_MISSING;
        racer->nWeaponCode = RACER_WEAPON_UNEQUIPPED;
        racer->health = RACER_RESET_FULL_RESOURCE;
        racer->activeFieldMode = 0;
        racer->weaponAimDirection[0] = 0;
        racer->weaponAimDirection[1] = 0;
        racer->weaponAimDirection[2] = RACER_RESET_AIM_Z;
        racer->trackProbe.unrecoveredTrackState[1] =
            racer->vehicleParameters->unrecoveredGripParameters[0];
        racer->storedPortalProgress = RACER_RESET_MISSING;
        if (!racer->effectsInitialized) {
            CreateRacerContactEffect(racer);
            CreateRacerProjectedShadow(racer);
            racer->weaponController = CreateRacerWeaponController(racer);
            CreateRacerImpactEffect(racer);
            racer->particleEmitter = CreateRacerTriangleParticlePool(racer);
            racer->raceMarkerBillboard = 0;
            racer->effectsInitialized = 1;
        }
        racer->trackProbe.unrecoveredTrackState[0] = 1;
        racer->requestedWeaponSoundCode = RACER_RESET_MISSING;
        racer->sustainedWeaponSoundCode = RACER_RESET_MISSING;
        racer->lastRateLimitedSoundTick = 0;
        racer->nearbyPickupCount = 0;
        racer->screenFlashIntensity = 0;
        racer->transparency = 0;
        racer->aiWeaponCooldownFrames = 0;
        racer->rearTrackContact.velocityCorrection[0] = 0;
        racer->rearTrackContact.velocityCorrection[1] = 0;
        racer->rearTrackContact.velocityCorrection[2] = 0;
        racer->rearTrackContact.surfaceCorrection[0] = 0;
        racer->rearTrackContact.surfaceCorrection[1] = 0;
        racer->rearTrackContact.surfaceCorrection[2] = 0;
        racer->rearTrackContact.kind = RACER_RESET_MISSING;
        racer->rearTrackContact.contactKindMask = 0;
        racer->frontTrackContact.velocityCorrection[0] = 0;
        racer->frontTrackContact.velocityCorrection[1] = 0;
        racer->frontTrackContact.velocityCorrection[2] = 0;
        racer->frontTrackContact.surfaceCorrection[0] = 0;
        racer->frontTrackContact.surfaceCorrection[1] = 0;
        racer->frontTrackContact.surfaceCorrection[2] = 0;
        racer->frontTrackContact.kind = RACER_RESET_MISSING;
        racer->frontTrackContact.contactKindMask = 0;
        racer->cachedFrontTrackContact.velocityCorrection[0] = 0;
        racer->cachedFrontTrackContact.velocityCorrection[1] = 0;
        racer->cachedFrontTrackContact.velocityCorrection[2] = 0;
        racer->cachedFrontTrackContact.surfaceCorrection[0] = 0;
        racer->cachedFrontTrackContact.surfaceCorrection[1] = 0;
        racer->cachedFrontTrackContact.surfaceCorrection[2] = 0;
        racer->cachedFrontTrackContact.kind = RACER_RESET_MISSING;
        racer->cachedFrontTrackContact.contactKindMask = 0;
        racer->cachedRearTrackContact.velocityCorrection[0] = 0;
        racer->cachedRearTrackContact.velocityCorrection[1] = 0;
        racer->cachedRearTrackContact.velocityCorrection[2] = 0;
        racer->cachedRearTrackContact.surfaceCorrection[0] = 0;
        racer->cachedRearTrackContact.surfaceCorrection[1] = 0;
        racer->cachedRearTrackContact.surfaceCorrection[2] = 0;
        racer->cachedRearTrackContact.kind = RACER_RESET_MISSING;
        racer->cachedRearTrackContact.contactKindMask = 0;
        racer->velocityInitialized = 0;
        racer->camera = 0;
        racer->finishMovementFlag = 0;
        racer->racerContactFlag = 0;
        racer->recoveryPortalFlag = 0;
        racer->unrecoveredControlTail[0] = 0;
        racer->travelPhase = 0;
        racer->travelPhaseStep = 0;
        racer->modelHeightOffset[0] = 0;
        racer->modelHeightOffset[1] = 0;
        racer->modelHeightOffset[2] = 0;
        racer->aiWeaponDelayFrames = 0;
        racer->recoveryState = 0;
        racer->recordNotificationFrames = 0;
        racer->lapNotificationFrames = 0;
        racer->finishMotionFlag = 0;
        racer->steeringDisruption = 0;
        racer->lastProjectileLaunchTick = RACER_RESET_MISSING;
        racer->lastHitTick = RACER_RESET_MISSING;
        racer->weaponActiveFrames = 0;
        racer->weaponActivityFrames = 0;
        racer->impactFlashFrames = 0;
        racer->aiPrimaryFireDecisionFrames = RACER_RESET_AI_FIRE_TICKS;
        racer->aiPrimaryFireEnabled = 0;
    }
}
