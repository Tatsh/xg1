#include "n64/drafts/areaexplosionupdate.h"

#include "n64/drafts/weaponupdate.h"

void UpdateAreaExplosionWithDebris(AreaExplosion *object, void *previous) {
    f32 displacement[3], gravity[3], axis[3];
    f32 radius, distance, falloff, impulse, damage, damping;
    s32 i;
    RacerPhysicsStateCandidate *racer;

    if (object->shellPhase >= 0) {
        if (object->shellPhase <= AREA_UPDATE_PULSED_SHELL) {
            object->expansionWeight += AREA_UPDATE_WEIGHT_STEP;
            if (object->expansionWeight >= AREA_UPDATE_WEIGHT_LIMIT) {
                object->shellPhase = AREA_EXPLOSION_SHELL_FINISHED;
                object->expansionWeight = AREA_UPDATE_FINAL_WEIGHT;
            }
            object->expansionProgress = InterpolateFloatWith4096Weight(
                0, AREA_UPDATE_PROGRESS_MAX, object->expansionWeight);
            object->radius =
                InterpolateFloatWith4096Weight(0, object->maximumRadius, object->expansionWeight);
            if (object->expansionWeight > AREA_UPDATE_FADE_WEIGHT) {
                object->shellOpacity = InterpolateFloatWith4096Weight(
                    AREA_UPDATE_SHELL_OPACITY_BASE, 0, object->expansionWeight);
            }
        }
        if (object->shellPhase == AREA_UPDATE_INITIAL_SHELL) {
            radius = object->maximumRadius * AREA_UPDATE_RADIUS_SCALE;
            ApplyRadialRacerScreenFlash(0, object->position, radius * AREA_UPDATE_FLASH_SCALE);
            for (i = 0; i < g_nCollisionRacerLimit; i++) {
                racer = &g_adRacerPhysicsStates[i];
                displacement[0] = racer->position[0] - object->position[0];
                displacement[1] = racer->position[1] - object->position[1];
                displacement[2] = racer->position[2] - object->position[2];
                distance = __builtin_sqrtf(displacement[0] * displacement[0] +
                                           displacement[1] * displacement[1] +
                                           displacement[2] * displacement[2]);
                if (distance <= radius) {
                    falloff = AREA_UPDATE_FALLOFF_FULL - distance / radius;
                    impulse = falloff * AREA_UPDATE_IMPULSE_RANGE + AREA_UPDATE_IMPULSE_BASE;
                    damage = (object->maximumDamage - object->minimumDamage) * falloff +
                             object->minimumDamage;
                    gravity[0] = racer->gravity.acceleration[0];
                    gravity[1] = racer->gravity.acceleration[1];
                    gravity[2] = racer->gravity.acceleration[2];
                    CrossProductWithXAxisFallback(racer->weaponAimDirection, gravity, axis);
                    if (DotProduct3(displacement, axis) >= 0.0) {
                        impulse = -impulse;
                    }
                    impulse *=
                        (f32)(AREA_UPDATE_MASS_SCALE / (racer->vehicleParameters->collisionWeight +
                                                        AREA_UPDATE_MASS_OFFSET));
                    displacement[0] = axis[0] * impulse;
                    displacement[1] = axis[1] * impulse;
                    displacement[2] = axis[2] * impulse;
                    gravity[0] = -displacement[0];
                    gravity[1] = -displacement[1];
                    gravity[2] = -displacement[2];
                    ApplyRacerImpactDamage(racer, gravity, damage);
                    damping = racer->health * AREA_UPDATE_HEALTH_DAMPING;
                    racer->velocity[0] *= damping;
                    racer->velocity[1] *= damping;
                    racer->velocity[2] *= damping;
                    racer->previousVelocity[0] *= damping;
                    racer->previousVelocity[1] *= damping;
                    racer->previousVelocity[2] *= damping;
                    racer->velocity[0] += displacement[0];
                    racer->velocity[1] += displacement[1];
                    racer->velocity[2] += displacement[2];
                    racer->previousVelocity[0] += displacement[0];
                    racer->previousVelocity[1] += displacement[1];
                    racer->previousVelocity[2] += displacement[2];
                    racer->inputEffectFrames = AREA_UPDATE_INPUT_EFFECT_FRAMES;
                }
            }
            object->shellPhase = AREA_UPDATE_PULSED_SHELL;
        }
    }
    if (object->debrisPhase == AREA_UPDATE_EXPANDING_DEBRIS) {
        object->texturePhase++;
        for (i = 0; i < AREA_EXPLOSION_DEBRIS_COUNT; i++) {
            object->debrisPositions[i][0] += object->debrisVelocities[i][0];
            object->debrisPositions[i][1] += object->debrisVelocities[i][1];
            object->debrisPositions[i][2] += object->debrisVelocities[i][2];
            object->debrisVelocities[i][0] += object->debrisAcceleration[0];
            object->debrisVelocities[i][1] += object->debrisAcceleration[1];
            object->debrisVelocities[i][2] += object->debrisAcceleration[2];
            object->debrisAngles[i][0] +=
                g_adAreaExplosionDebrisSpin[i][0] * AREA_UPDATE_DEBRIS_SPIN_SCALE;
            object->debrisAngles[i][1] +=
                g_adAreaExplosionDebrisSpin[i][1] * AREA_UPDATE_DEBRIS_SPIN_SCALE;
            object->debrisAngles[i][2] +=
                g_adAreaExplosionDebrisSpin[i][2] * AREA_UPDATE_DEBRIS_SPIN_SCALE;
        }
        object->remainingDebrisFrames--;
        if (object->remainingDebrisFrames < AREA_UPDATE_DEBRIS_FADE_FRAMES) {
            object->debrisOpacity -= AREA_UPDATE_DEBRIS_FADE_STEP;
        }
        if (!object->remainingDebrisFrames) {
            object->debrisPhase = AREA_EXPLOSION_DEBRIS_FINISHED;
        }
    }
    if (object->shellPhase == AREA_EXPLOSION_SHELL_FINISHED &&
        object->debrisPhase == AREA_EXPLOSION_DEBRIS_FINISHED) {
        g_nCombatEffectRemovalRequested = AREA_UPDATE_REMOVE;
    }
}
