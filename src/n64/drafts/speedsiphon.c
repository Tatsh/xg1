#include "n64/drafts/speedsiphon.h"

#include "common/libultra/include/memory.h"
#include "n64/combateffect.h"

void UpdateRacerSpeedSiphonBeam(RacerSpeedSiphonBeamPrefix *beam, void *previous) {
    f32 direction[3];
    f32 velocity[3];
    f32 gravity[3];
    f32 start[3];
    f32 end[3];
    f32 normal[3];
    RacerPhysicsStateCandidate *racer = beam->racer;
    WeaponUpdateControllerCandidate *controller =
        (WeaponUpdateControllerCandidate *)racer->weaponController;
    RacerPhysicsStateCandidate *target;
    s32 index;
    s32 nearestIndex;
    f32 nearestDistance;
    f32 distance;
    f32 projection;
    f64 gravityDot;

    (void)previous;
    if (--beam->remainingFrames == 0) {
        if (controller->soundEffectHandle >= 0) {
            ClearSoundEffectUserData(controller->soundEffectHandle);
            controller->soundEffectHandle = -1;
        }
        controller->phase = WEAPON_UPDATE_ACTIVE;
        g_nCombatEffectRemovalRequested = 1;
        return;
    }
    beam->origin[0] = controller->addedOffset[0] + racer->position[0];
    beam->origin[1] = controller->addedOffset[1] + racer->position[1];
    beam->origin[2] = controller->addedOffset[2] + racer->position[2];
    nearestDistance = g_flSpeedSiphonMaximumRange;
    gravity[0] = racer->gravity.acceleration[0];
    gravity[1] = racer->gravity.acceleration[1];
    gravity[2] = racer->gravity.acceleration[2];
    nearestIndex = SPEED_SIPHON_NO_TARGET;
    for (index = 0; index < g_nCollisionRacerLimit; index++) {
        if (&g_adRacerPhysicsStates[index] == beam->racer ||
            g_adRacerPhysicsStates[index].transparency) {
            continue;
        }
        direction[0] = g_adRacerPhysicsStates[index].position[0] - racer->position[0];
        direction[1] = g_adRacerPhysicsStates[index].position[1] - racer->position[1];
        direction[2] = g_adRacerPhysicsStates[index].position[2] - racer->position[2];
        distance = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                   direction[2] * direction[2]);
        if (distance < nearestDistance && (f64)distance > 0.0) {
            NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
            if ((f64)DotProduct3(direction, racer->weaponAimDirection) < 0.0) {
                continue;
            }
            gravityDot = DotProduct3(direction, gravity);
            if (gravityDot > g_dSpeedSiphonMaximumGravityDot ||
                gravityDot < g_dSpeedSiphonMinimumGravityDot) {
                continue;
            }
            nearestIndex = index;
            nearestDistance = distance;
        }
    }
    if (nearestIndex == SPEED_SIPHON_NO_TARGET || beam->phase == SPEED_SIPHON_FADING) {
        if (beam->phase == SPEED_SIPHON_FADING) {
            beam->length =
                InterpolateFloatWith4096Weight(beam->length, 0.0f, g_flSpeedSiphonFadeWeight);
            beam->width = InterpolateFloatWith4096Weight(
                beam->width, g_flSpeedSiphonFadeWidth, g_flSpeedSiphonFadeWeight);
        } else {
            if (beam->phase == SPEED_SIPHON_SEARCHING) {
                if (beam->acquisitionGraceFrames == 0 ||
                    beam->remainingFrames == SPEED_SIPHON_FADE_FRAMES) {
                    beam->phase = SPEED_SIPHON_FADING;
                    beam->remainingFrames = SPEED_SIPHON_FADE_FRAMES;
                } else {
                    beam->acquisitionGraceFrames--;
                }
            }
            beam->length = InterpolateFloatWith4096Weight(
                beam->length, g_flSpeedSiphonSearchLength, g_flSpeedSiphonSearchWeight);
            beam->width = InterpolateFloatWith4096Weight(
                beam->width, g_flSpeedSiphonSearchWidth, g_flSpeedSiphonSearchWeight);
        }
        memcpy(controller->effect.aimed.direction, racer->weaponAimDirection, sizeof(direction));
        memcpy(direction, racer->weaponAimDirection, sizeof(direction));
    } else {
        beam->length =
            InterpolateFloatWith4096Weight(beam->length,
                                           (f32)((f64)nearestDistance * g_dSpeedSiphonLengthScale),
                                           SPEED_SIPHON_TRACKING_LENGTH_WEIGHT);
        beam->width = InterpolateFloatWith4096Weight(
            beam->width, g_flSpeedSiphonTrackingWidth, nearestDistance);
        target = &g_adRacerPhysicsStates[nearestIndex];
        direction[0] = target->position[0] - racer->position[0];
        direction[1] = target->position[1] - racer->position[1];
        direction[2] = target->position[2] - racer->position[2];
        projection = DotProduct3(controller->upVector, direction);
        controller->effect.aimed.direction[0] = direction[0] - controller->upVector[0] * projection;
        controller->effect.aimed.direction[1] = direction[1] - controller->upVector[1] * projection;
        controller->effect.aimed.direction[2] = direction[2] - controller->upVector[2] * projection;
        memcpy(velocity, target->frameDisplacement, sizeof(velocity));
        if ((f64)__builtin_sqrtf(velocity[0] * velocity[0] + velocity[1] * velocity[1] +
                                 velocity[2] * velocity[2]) > 0.0) {
            velocity[0] = (f32)((f64)velocity[0] * g_dSpeedSiphonVelocityFraction);
            velocity[1] = (f32)((f64)velocity[1] * g_dSpeedSiphonVelocityFraction);
            velocity[2] = (f32)((f64)velocity[2] * g_dSpeedSiphonVelocityFraction);
            target->velocity[0] -= velocity[0];
            target->velocity[1] -= velocity[1];
            target->velocity[2] -= velocity[2];
            target->previousVelocity[0] -= velocity[0];
            target->previousVelocity[1] -= velocity[1];
            target->previousVelocity[2] -= velocity[2];
            memcpy(velocity, racer->frameDisplacement, sizeof(velocity));
            velocity[0] = (f32)((f64)velocity[0] * g_dSpeedSiphonVelocityFraction);
            velocity[1] = (f32)((f64)velocity[1] * g_dSpeedSiphonVelocityFraction);
            velocity[2] = (f32)((f64)velocity[2] * g_dSpeedSiphonVelocityFraction);
            racer->velocity[0] += velocity[0];
            racer->velocity[1] += velocity[1];
            racer->velocity[2] += velocity[2];
            racer->previousVelocity[0] += velocity[0];
            racer->previousVelocity[1] += velocity[1];
            racer->previousVelocity[2] += velocity[2];
        }
        memcpy(start, racer->chassisEndpoints[0], sizeof(start));
        memcpy(end, target->chassisEndpoints[0], sizeof(end));
        if (beam->remainingFrames == SPEED_SIPHON_FADE_FRAMES ||
            ResolveCurrentTrackSegmentCollision(start, end, normal)) {
            beam->phase = SPEED_SIPHON_FADING;
            beam->remainingFrames = SPEED_SIPHON_FADE_FRAMES;
        }
    }
    beam->direction[0] = InterpolateFloatWith4096Weight(
        beam->direction[0], direction[0], g_flSpeedSiphonDirectionWeight);
    beam->direction[1] = InterpolateFloatWith4096Weight(
        beam->direction[1], direction[1], g_flSpeedSiphonDirectionWeight);
    beam->direction[2] = InterpolateFloatWith4096Weight(
        beam->direction[2], direction[2], g_flSpeedSiphonDirectionWeight);
    beam->secondTextureOffset += SPEED_SIPHON_SECOND_TEXTURE_STEP;
    beam->firstTextureOffset += SPEED_SIPHON_FIRST_TEXTURE_STEP;
}
