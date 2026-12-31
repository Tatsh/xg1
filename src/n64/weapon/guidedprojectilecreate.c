#include "n64/weapon/guidedprojectilecreate.h"

#include "n64/track/pathresolve.h"
#include "n64/track/recoveryportal.h"
#include "n64/weapon/weaponupdate.h"

void CreateTrackGuidedAreaProjectile(RacerPhysicsStateCandidate *racer) {
    f32 position[3], up[3];
    TrackGuidedAreaProjectilePrefix *projectile;
    TrackGuidedAreaProjectileUpdateView *object;
    f32 *pathPosition;
    f32 *direction;
    f32 positionWeight;
    s32 index;

    object = AllocateCombatEffectSlot(racer->nWeaponCode);
    projectile = (TrackGuidedAreaProjectilePrefix *)object;
    if (object) {
        object->update = UpdateTrackGuidedAreaProjectile;
        object->render = RenderTrackGuidedAreaProjectile;
        object->flags |= GUIDED_CREATE_RENDER_FLAGS;
        *(GuidedProjectileHistoryVector *)object->projectile.position =
            *(GuidedProjectileHistoryVector *)racer->chassisEndpoints[0];
        projectile->owner = racer;
        projectile->path = racer->trackProbe.path;
        projectile->remainingFrames = GUIDED_CREATE_LIFETIME;
        projectile->textureScroll = 0;
        projectile->unrecoveredClearedWord = 0;
        projectile->historyPhase = 0;
        projectile->scale = g_flGuidedProjectileInitialScale;
        direction = projectile->path.sampleDirections[projectile->path.activeSample];
        pathPosition = projectile->path.samplePositions[projectile->path.activeSample];
        position[0] = pathPosition[0] + direction[0] * g_dGuidedProjectileLaunchForwardDistance;
        position[1] = pathPosition[1] + direction[1] * g_dGuidedProjectileLaunchForwardDistance;
        position[2] = pathPosition[2] + direction[2] * g_dGuidedProjectileLaunchForwardDistance;
        ResolveTrackPathProbeBranches(&projectile->path, position, up);
        for (index = 0; index < GUIDED_PROJECTILE_HISTORY_COUNT; index++) {
            *(GuidedProjectileHistoryVector *)projectile->historyPositions[index] =
                *(GuidedProjectileHistoryVector *)racer->chassisEndpoints[0];
            *(GuidedProjectileHistoryVector *)projectile->historyDirections[index] =
                *(GuidedProjectileHistoryVector *)racer->weaponAimDirection;
            *(GuidedProjectileHistoryVector *)projectile->historyUpVectors[index] =
                *(GuidedProjectileHistoryVector *)racer->upVector;
        }
        positionWeight = g_flGuidedProjectileLaunchPositionWeight;
        object->projectile.position[0] = InterpolateFloatWith4096Weight(
            object->projectile.position[0], pathPosition[0], positionWeight);
        object->projectile.position[1] = InterpolateFloatWith4096Weight(
            object->projectile.position[1], pathPosition[1], positionWeight);
        object->projectile.position[2] = InterpolateFloatWith4096Weight(
            object->projectile.position[2], pathPosition[2], positionWeight);
        *(GuidedProjectileHistoryVector *)projectile->historyPositions[0] =
            *(GuidedProjectileHistoryVector *)object->projectile.position;
        *(GuidedProjectileHistoryVector *)projectile->historyDirections[0] =
            *(GuidedProjectileHistoryVector *)
                 projectile->path.sampleDirections[projectile->path.activeSample];
        *(GuidedProjectileHistoryVector *)projectile->historyUpVectors[0] =
            *(GuidedProjectileHistoryVector *)
                 projectile->path.sampleUpVectors[projectile->path.activeSample];
        projectile->velocity[0] = 0;
        projectile->velocity[1] = 0;
        projectile->velocity[2] = 0;
        object->soundHandle = QueueCallbackSoundEffect(
            GUIDED_CREATE_SOUND_SAMPLE, HandleTrackGuidedProjectileSound, (u32)object, 0);
    }
}
