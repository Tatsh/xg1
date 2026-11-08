#include "n64/drafts/spinningblastupdate.h"

#include "n64/drafts/weaponupdate.h"

void UpdateSpinningAreaBlast(AreaExplosion *object, void *previous) {
    f32 displacement[3], gravity[3], axis[3];
    f32 radius, distance, falloff, impulse, damage, damping;
    s32 i;
    RacerPhysicsStateCandidate *racer;

    if (object->shellPhase >= 0) {
        if (object->shellPhase <= AREA_UPDATE_PULSED_SHELL) {
            object->expansionWeight += g_flSpinningBlastWeightStep;
            if (object->expansionWeight >= g_flSpinningBlastWeightLimit) {
                object->shellPhase = AREA_EXPLOSION_SHELL_FINISHED;
                object->expansionWeight = g_flSpinningBlastFinalWeight;
            }
            object->expansionProgress = InterpolateFloatWith4096Weight(
                0, g_flSpinningBlastProgressMaximum, object->expansionWeight);
            object->radius =
                InterpolateFloatWith4096Weight(0, object->maximumRadius, object->expansionWeight);
            if (object->expansionWeight > g_flSpinningBlastFadeWeight) {
                object->shellOpacity = InterpolateFloatWith4096Weight(
                    g_flSpinningBlastOpacityBase, 0, object->expansionWeight);
            }
        }
        if (object->shellPhase == AREA_UPDATE_INITIAL_SHELL) {
            radius = object->maximumRadius * g_dSpinningBlastRadiusScale;
            for (i = 0; i < g_nCollisionRacerLimit; i++) {
                racer = &g_adRacerPhysicsStates[i];
                displacement[0] = racer->position[0] - object->position[0];
                displacement[1] = racer->position[1] - object->position[1];
                displacement[2] = racer->position[2] - object->position[2];
                distance = __builtin_sqrtf(displacement[0] * displacement[0] +
                                           displacement[1] * displacement[1] +
                                           displacement[2] * displacement[2]);
                if (distance <= radius) {
                    falloff = g_dSpinningBlastFullFalloff - distance / radius;
                    impulse = falloff * g_dSpinningBlastImpulseRange + g_dSpinningBlastImpulseBase;
                    damage = (object->maximumDamage - object->minimumDamage) * falloff +
                             object->minimumDamage;
                    gravity[0] = racer->gravity.acceleration[0];
                    gravity[1] = racer->gravity.acceleration[1];
                    gravity[2] = racer->gravity.acceleration[2];
                    CrossProductWithXAxisFallback(
                        g_adRacerPhysicsStates[i].weaponAimDirection, gravity, axis);
                    if (DotProduct3(displacement, axis) >= 0.0) {
                        impulse = -impulse;
                    }
                    impulse *= (f32)(g_dSpinningBlastMassScale /
                                     (racer->vehicleParameters->collisionWeight +
                                      g_dSpinningBlastMassOffset));
                    displacement[0] = axis[0] * impulse;
                    displacement[1] = axis[1] * impulse;
                    displacement[2] = axis[2] * impulse;
                    gravity[0] = -displacement[0];
                    gravity[1] = -displacement[1];
                    gravity[2] = -displacement[2];
                    ApplyRacerImpactDamage(racer, gravity, damage);
                    damping = racer->health * g_dSpinningBlastHealthDamping;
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
    if (object->shellPhase == AREA_EXPLOSION_SHELL_FINISHED) {
        g_nCombatEffectRemovalRequested = AREA_UPDATE_REMOVE;
    }
}
