#include "n64/effect/spinningblastupdate.h"

#include "n64/weapon/weaponupdate.h"

void UpdateSpinningAreaBlast(AreaExplosion *object, void *previous) {
    AreaExplosion *shell = object;
    f32 displacement[3], gravity[3], axis[3];
    f32 radius, distance, falloff, impulse, damage, damping;
    s32 i;
    RacerPhysicsStateCandidate *racer;

    if (shell->shellPhase >= 0) {
        if (shell->shellPhase <= AREA_UPDATE_PULSED_SHELL) {
            shell->expansionWeight += g_flSpinningBlastWeightStep;
            if (shell->expansionWeight >= g_flSpinningBlastWeightLimit) {
                shell->shellPhase = AREA_EXPLOSION_SHELL_FINISHED;
                shell->expansionWeight = g_flSpinningBlastFinalWeight;
            }
            shell->expansionProgress = InterpolateFloatWith4096Weight(
                0, g_flSpinningBlastProgressMaximum, shell->expansionWeight);
            shell->radius =
                InterpolateFloatWith4096Weight(0, shell->maximumRadius, shell->expansionWeight);
            if (shell->expansionWeight > g_flSpinningBlastFadeWeight) {
                shell->shellOpacity = InterpolateFloatWith4096Weight(
                    g_flSpinningBlastOpacityBase, 0, shell->expansionWeight);
            }
        }
        if (shell->shellPhase == AREA_UPDATE_INITIAL_SHELL) {
            radius = shell->maximumRadius * g_dSpinningBlastRadiusScale;
            for (i = 0; i < g_nCollisionRacerLimit; i++) {
                racer = &g_adRacerPhysicsStates[i];
                displacement[0] = racer->position[0] - object->position[0];
                displacement[1] = racer->position[1] - object->position[1];
                displacement[2] = racer->position[2] - object->position[2];
                distance = __builtin_sqrtf(displacement[0] * displacement[0] +
                                           displacement[1] * displacement[1] +
                                           displacement[2] * displacement[2]);
                if (distance <= radius) {
                    falloff = distance / radius;
                    falloff = g_dSpinningBlastFullFalloff - falloff;
                    impulse = falloff * g_dSpinningBlastImpulseRange + g_dSpinningBlastImpulseBase;
                    damage = (shell->maximumDamage - shell->minimumDamage) * falloff +
                             shell->minimumDamage;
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
            shell->shellPhase = AREA_UPDATE_PULSED_SHELL;
        }
    }
    if (shell->shellPhase == AREA_EXPLOSION_SHELL_FINISHED) {
        g_nCombatEffectRemovalRequested = AREA_UPDATE_REMOVE;
    }
}
