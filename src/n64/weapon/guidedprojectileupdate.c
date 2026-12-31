#include "n64/weapon/guidedprojectileupdate.h"

#include "n64/audio/sound.h"
#include "n64/effect/combateffect.h"
#include "n64/scene/scene.h"
#include "n64/weapon/weaponupdate.h"

void UpdateTrackGuidedAreaProjectile(TrackGuidedAreaProjectileUpdateView *object, void *previous) {
    TrackGuidedAreaProjectilePrefix *projectile;
    f32 position[3], up[3], negativePosition[3];
    f32 *pathPosition, *direction;
    f32 width, targetScale;
    s32 i;
    RacerPhysicsStateCandidate *racer;

    projectile = (TrackGuidedAreaProjectilePrefix *)object;
    if (--projectile->remainingFrames == 0) {
        if (object->soundHandle >= 0) {
            ClearSoundEffectUserData(object->soundHandle);
            object->soundHandle = GUIDED_PROJECTILE_NO_SOUND;
        }
        g_nCombatEffectRemovalRequested = GUIDED_PROJECTILE_REMOVE;
    }
    negativePosition[0] = -object->projectile.position[0];
    negativePosition[1] = -object->projectile.position[1];
    negativePosition[2] = -object->projectile.position[2];
    direction = projectile->path.sampleDirections[projectile->path.activeSample];
    pathPosition = projectile->path.samplePositions[projectile->path.activeSample];
    position[0] = pathPosition[0] + direction[0] * g_dGuidedProjectileForwardDistance;
    position[1] = pathPosition[1] + direction[1] * g_dGuidedProjectileForwardDistance;
    position[2] = pathPosition[2] + direction[2] * g_dGuidedProjectileForwardDistance;
    ResolveTrackPathProbeBranches(&projectile->path, position, up);
    if (++projectile->historyPhase >= GUIDED_PROJECTILE_PHASE_COUNT) {
        projectile->historyPhase = 0;
    }
    object->projectile.position[0] = InterpolateFloatWith4096Weight(
        object->projectile.position[0], pathPosition[0], g_flGuidedProjectilePositionWeight);
    object->projectile.position[1] = InterpolateFloatWith4096Weight(
        object->projectile.position[1], pathPosition[1], g_flGuidedProjectilePositionWeight);
    object->projectile.position[2] = InterpolateFloatWith4096Weight(
        object->projectile.position[2], pathPosition[2], g_flGuidedProjectilePositionWeight);
    *(GuidedProjectileHistoryVector *)projectile->historyPositions[projectile->historyPhase >> 1] =
        *(GuidedProjectileHistoryVector *)object->projectile.position;
    *(GuidedProjectileHistoryVector *)projectile->historyDirections[projectile->historyPhase >> 1] =
        *(GuidedProjectileHistoryVector *)
             projectile->path.sampleDirections[projectile->path.activeSample];
    *(GuidedProjectileHistoryVector *)projectile->historyUpVectors[projectile->historyPhase >> 1] =
        *(GuidedProjectileHistoryVector *)
             projectile->path.sampleUpVectors[projectile->path.activeSample];
    if (projectile->path.sideWidths[0] < projectile->path.sideWidths[1]) {
        width = projectile->path.sideWidths[0];
    } else {
        width = projectile->path.sideWidths[1];
    }
    targetScale = width * g_dGuidedProjectileWidthScale;
    if (projectile->remainingFrames > GUIDED_PROJECTILE_FADE_FRAMES) {
        projectile->scale = InterpolateFloatWith4096Weight(
            projectile->scale, targetScale, GUIDED_PROJECTILE_SCALE_WEIGHT);
    } else {
        projectile->scale =
            InterpolateFloatWith4096Weight(projectile->scale, 0, GUIDED_PROJECTILE_SCALE_WEIGHT);
    }
    projectile->textureScroll += GUIDED_PROJECTILE_SCROLL_TICK;
    projectile->velocity[0] = negativePosition[0] + object->projectile.position[0];
    projectile->velocity[1] = negativePosition[1] + object->projectile.position[1];
    projectile->velocity[2] = negativePosition[2] + object->projectile.position[2];

    /* The original loop rereads the limit after each racer and the tick on each hit. */
    for (i = 0; i < *(volatile s32 *)&g_nCollisionRacerLimit; ++i) {
        racer = &g_adRacerPhysicsStates[i];
        if (racer != projectile->owner) {
            /* The distance sum uses X, Z, Y order for its single-precision rounding. */
            position[0] = racer->position[0] - object->projectile.position[0];
            position[2] = racer->position[1] - object->projectile.position[1];
            position[1] = racer->position[2] - object->projectile.position[2];
            if (__builtin_sqrtf(position[0] * position[0] + position[1] * position[1] +
                                position[2] * position[2]) <= width) {
                racer->steeringDisruption = g_flGuidedProjectileSteeringDisruption;
                racer->inputEffectFrames = GUIDED_PROJECTILE_INPUT_EFFECT_FRAMES;
                racer->lastHitTick = *(volatile s32 *)&g_nSimulationTick;
            }
        }
    }
}
