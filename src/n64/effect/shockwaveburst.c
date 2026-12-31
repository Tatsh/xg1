#include "n64/effect/shockwaveburst.h"

#include "n64/audio/sound.h"
#include "n64/effect/areaexplosioncreate.h"
#include "n64/effect/beamemitter.h"
#include "n64/effect/shockwaveupdate.h"
#include "n64/track/recoveryportal.h"
#include "n64/weapon/weaponupdate.h"

void UpdateStaggeredShockwaveBurst(StaggeredShockwaveBurstPrefixCandidate *object, void *previous) {
    f32 displacement[3], gravity[3], axis[3];
    f32 radius, distance, falloff, impulse, damage, damping;
    StaggeredShockwaveBurstPrefixCandidate *burst = object;
    s32 i, active;
    u32 angle;

    active = 0;
    for (i = 0; i < SHOCKWAVE_PULSE_COUNT; i++) {
        switch (object->pulsePhases[i]) {
        case SHOCKWAVE_PULSE_WAITING:
            active = 1;
            if (object->pulseDelays[i] != 0.0f) {
                object->pulseDelays[i] -= SHOCK_UPDATE_DELAY_STEP;
            }
            if (object->pulseDelays[i] == 0.0f) {
                object->pulsePhases[i] = SHOCKWAVE_PULSE_EXPANDING;
                object->pulseWeights[i] = 0;
            }
            break;
        case SHOCKWAVE_PULSE_EXPANDING:
            active = 1;
            object->pulseWeights[i] += SHOCK_UPDATE_EXPANSION_STEP;
            if (object->pulseWeights[i] >= SHOCK_UPDATE_WEIGHT_LIMIT) {
                object->pulseWeights[i] = SHOCK_UPDATE_FINAL_WEIGHT;
                object->pulsePhases[i] = SHOCKWAVE_PULSE_FINISHED;
            }
            object->pulseScales[i] = InterpolateFloatWith4096Weight(
                0, object->pulseMaximumScales[i], object->pulseWeights[i]);
            if (object->pulseWeights[i] > SHOCK_UPDATE_FADE_WEIGHT) {
                object->pulseOpacities[i] = InterpolateFloatWith4096Weight(
                    SHOCK_UPDATE_EXPANSION_ALPHA, 0, object->pulseWeights[i]);
            }
            break;
        case SHOCKWAVE_PULSE_OSCILLATING:
            active = 1;
            object->pulseWeights[i] += SHOCK_UPDATE_OSCILLATION_STEP;
            if (object->pulseWeights[i] >= SHOCK_UPDATE_WEIGHT_LIMIT) {
                object->pulseWeights[i] = SHOCK_UPDATE_FINAL_WEIGHT;
                object->pulsePhases[i] = SHOCKWAVE_PULSE_FINISHED;
            }
            angle = InterpolateFloatWith4096Weight(
                SHOCK_UPDATE_ANGLE_FIRST, SHOCK_UPDATE_ANGLE_LAST, object->pulseWeights[i]);
            object->pulseScales[i] =
                sins(angle) * object->pulseMaximumScales[i] * SHOCK_UPDATE_SINE_SCALE;
            object->pulseOpacities[i] = InterpolateFloatWith4096Weight(
                SHOCK_UPDATE_OSCILLATION_ALPHA, 0, object->pulseWeights[i]);
            break;
        }
    }
    if (object->impactPending) {
        radius = object->pulseMaximumScales[0] * SHOCK_UPDATE_RADIUS_SCALE;
        for (i = 0; i < g_nCollisionRacerLimit; i++) {
            displacement[0] = g_adRacerPhysicsStates[i].position[0] - burst->position[0];
            displacement[1] = g_adRacerPhysicsStates[i].position[1] - burst->position[1];
            displacement[2] = g_adRacerPhysicsStates[i].position[2] - burst->position[2];
            distance = __builtin_sqrtf(displacement[0] * displacement[0] +
                                       displacement[1] * displacement[1] +
                                       displacement[2] * displacement[2]);
            if (distance <= radius) {
                falloff = distance / radius;
                falloff = SHOCK_UPDATE_FALLOFF_FULL - falloff;
                impulse = falloff * SHOCK_UPDATE_IMPULSE_RANGE + SHOCK_UPDATE_IMPULSE_BASE;
                damage = (object->maximumDamage - object->minimumDamage) * falloff +
                         object->minimumDamage;
                gravity[0] = g_adRacerPhysicsStates[i].gravity.acceleration[0];
                gravity[1] = g_adRacerPhysicsStates[i].gravity.acceleration[1];
                gravity[2] = g_adRacerPhysicsStates[i].gravity.acceleration[2];
                CrossProductWithXAxisFallback(
                    g_adRacerPhysicsStates[i].weaponAimDirection, gravity, axis);
                if (DotProduct3(displacement, axis) < 0.0) {
                    impulse = -impulse;
                }
                impulse *= (f32)(SHOCK_UPDATE_MASS_SCALE /
                                 (g_adRacerPhysicsStates[i].vehicleParameters->collisionWeight +
                                  SHOCK_UPDATE_MASS_OFFSET));
                displacement[0] = axis[0] * impulse;
                displacement[1] = axis[1] * impulse;
                displacement[2] = axis[2] * impulse;
                gravity[0] = -displacement[0];
                gravity[1] = -displacement[1];
                gravity[2] = -displacement[2];
                ApplyRacerImpactDamage(&g_adRacerPhysicsStates[i], gravity, damage);
                damping = g_adRacerPhysicsStates[i].health * SHOCK_UPDATE_HEALTH_DAMPING;
                g_adRacerPhysicsStates[i].velocity[0] *= damping;
                g_adRacerPhysicsStates[i].velocity[1] *= damping;
                g_adRacerPhysicsStates[i].velocity[2] *= damping;
                g_adRacerPhysicsStates[i].previousVelocity[0] *= damping;
                g_adRacerPhysicsStates[i].previousVelocity[1] *= damping;
                g_adRacerPhysicsStates[i].previousVelocity[2] *= damping;
                g_adRacerPhysicsStates[i].velocity[0] += displacement[0];
                g_adRacerPhysicsStates[i].velocity[1] += displacement[1];
                g_adRacerPhysicsStates[i].velocity[2] += displacement[2];
                g_adRacerPhysicsStates[i].previousVelocity[0] += displacement[0];
                g_adRacerPhysicsStates[i].previousVelocity[1] += displacement[1];
                g_adRacerPhysicsStates[i].previousVelocity[2] += displacement[2];
                g_adRacerPhysicsStates[i].inputEffectFrames = SHOCK_UPDATE_INPUT_FRAMES;
            }
        }
        object->impactPending = 0;
    }
    if (!active) {
        g_nCombatEffectRemovalRequested = SHOCK_UPDATE_REMOVE;
    }
}
