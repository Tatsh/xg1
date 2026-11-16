#include "n64/drafts/shockwaveburst.h"

#include "n64/drafts/areaexplosioncreate.h"
#include "n64/drafts/beamemitter.h"
#include "n64/drafts/shockwaveupdate.h"
#include "n64/drafts/weaponupdate.h"
#include "n64/recoveryportal.h"
#include "n64/sound.h"

enum {
    SHOCKWAVE_CREATE_POOL_KIND = 57,
    SHOCKWAVE_CREATE_RENDER_FLAGS = 1,
    SHOCKWAVE_CREATE_INITIAL_IMPACT_PENDING = 1,
    SHOCKWAVE_CREATE_INITIAL_PULSE_OPACITY = 255,
    SHOCKWAVE_CREATE_PULSE_DELAY_STEP = 6,
    SHOCKWAVE_CREATE_SOUND_SAMPLE = 37,
    SHOCKWAVE_CREATE_SOUND_ALL_LISTENERS = -1,
    SHOCKWAVE_CREATE_SOUND_VOLUME = 0xe000
};

s32 CreateStaggeredShockwaveBurst(
    f32 position[3], f32 up[4], f32 forward[3], u32 unusedTriggeringRacerMask, s32 storedOption) {
    StaggeredShockwaveBurstPrefixCandidate *object;
    s32 i;
    s32 delay;

    object = AllocateCombatEffectSlot(SHOCKWAVE_CREATE_POOL_KIND);
    if (object == 0) {
        return 0;
    }
    object->update = UpdateStaggeredShockwaveBurst;
    object->render = RenderStaggeredShockwaveBurst;
    object->renderFlags = SHOCKWAVE_CREATE_RENDER_FLAGS;
    object->position[0] = position[0];
    object->position[1] = position[1];
    object->position[2] = position[2];
    object->upVector[0] = up[1];
    object->upVector[1] = up[2];
    object->upVector[2] = up[3];
    object->forwardDirection[0] = forward[0];
    object->forwardDirection[1] = forward[1];
    object->forwardDirection[2] = forward[2];
    delay = 0;
    for (i = 0; i < SHOCKWAVE_PULSE_COUNT; i++) {
        object->pulseTextureSetups[i] = g_adAreaExplosionBeamMaterial;
        object->pulsePhases[i] = SHOCKWAVE_PULSE_WAITING;
        object->pulseScales[i] = SHOCKWAVE_INITIAL_PULSE_SCALE;
        object->pulseOpacities[i] = SHOCKWAVE_CREATE_INITIAL_PULSE_OPACITY;
        object->pulseWeights[i] = 0;
        object->pulseDelays[i] = (f32)delay;
        object->pulseMaximumScales[i] = SHOCKWAVE_INITIAL_MAXIMUM_PULSE_SCALE;
        delay += SHOCKWAVE_CREATE_PULSE_DELAY_STEP;
    }
    object->pulseMaximumScales[SHOCKWAVE_PULSE_COUNT - 1] = SHOCKWAVE_FINAL_MAXIMUM_PULSE_SCALE;
    object->pulsePhases[SHOCKWAVE_PULSE_COUNT - 1] = SHOCKWAVE_PULSE_OSCILLATING;
    object->pulseTextureSetups[SHOCKWAVE_PULSE_COUNT - 1] = g_adShockwavePulseMaterial;
    object->impactPending = SHOCKWAVE_CREATE_INITIAL_IMPACT_PENDING;
    object->storedOption = storedOption;
    object->minimumDamage = SHOCKWAVE_MINIMUM_DAMAGE;
    object->maximumDamage = SHOCKWAVE_MAXIMUM_DAMAGE;
    PlaySpatialSoundWithParameters(position[0],
                                   position[1],
                                   position[2],
                                   0,
                                   0,
                                   0,
                                   SHOCKWAVE_CREATE_SOUND_SAMPLE,
                                   SHOCKWAVE_CREATE_SOUND_ALL_LISTENERS,
                                   SHOCKWAVE_CREATE_SOUND_VOLUME);
    (void)unusedTriggeringRacerMask;
    return 1;
}

void UpdateStaggeredShockwaveBurst(StaggeredShockwaveBurstPrefixCandidate *object, void *previous) {
    f32 displacement[3], gravity[3], axis[3];
    f32 radius, distance, falloff, impulse, damage, damping;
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
            displacement[0] = g_adRacerPhysicsStates[i].position[0] - object->position[0];
            displacement[1] = g_adRacerPhysicsStates[i].position[1] - object->position[1];
            displacement[2] = g_adRacerPhysicsStates[i].position[2] - object->position[2];
            distance = __builtin_sqrtf(displacement[0] * displacement[0] +
                                       displacement[1] * displacement[1] +
                                       displacement[2] * displacement[2]);
            if (distance <= radius) {
                falloff = SHOCK_UPDATE_FALLOFF_FULL - distance / radius;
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

void RenderStaggeredShockwaveBurst(RacerCameraState *camera,
                                   StaggeredShockwaveBurstPrefixCandidate *object,
                                   s32 bufferIndex) {
    f32 transform[4][4];
    f32 world[4][4];
    f32 orientation[4][4];
    Mtx reflectionMatrix;
    f32 xAngle;
    f32 yAngle;
    f32 zAngle;
    s32 i;

    object->displayListStart = g_pAlternateDisplayListCursor;
    guLookAtReflect(&reflectionMatrix,
                    &object->reflections[bufferIndex],
                    camera->eyePosition[0] - camera->targetPosition[0],
                    camera->eyePosition[1] - camera->targetPosition[1],
                    camera->eyePosition[2] - camera->targetPosition[2],
                    0,
                    0,
                    0,
                    camera->upVector[0],
                    camera->upVector[1],
                    camera->upVector[2]);
    gSPLookAt(g_pAlternateDisplayListCursor++, &object->reflections[bufferIndex]);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionSetup);
    gDPSetRenderMode(g_pAlternateDisplayListCursor++, AREA_EXPLOSION_RENDER_MODE(ZMODE_XLU), 0);
    BuildDirectionUpOrientationMatrixF(orientation,
                                       object->forwardDirection[0],
                                       object->forwardDirection[1],
                                       object->forwardDirection[2],
                                       -object->upVector[0],
                                       -object->upVector[1],
                                       -object->upVector[2]);
    for (i = SHOCKWAVE_PULSE_COUNT - 1; i >= 0; i--) {
        switch (object->pulsePhases[i]) {
        case SHOCKWAVE_PULSE_EXPANDING:
            gSPDisplayList(g_pAlternateDisplayListCursor++, object->pulseTextureSetups[i]);
            BuildScaleMatrix4x4(transform,
                                object->pulseScales[i],
                                SHOCKWAVE_HEIGHT_MAXIMUM - i * SHOCKWAVE_HEIGHT_STEP,
                                object->pulseScales[i]);
            CopyMatrixWithAddedTranslation(transform, world, 0, SHOCKWAVE_LOCAL_Y_OFFSET, 0);
            MultiplyMatrices4x4AliasSafe(world, orientation, transform);
            CopyMatrixWithAddedTranslation(transform,
                                           world,
                                           object->position[0] - camera->eyePosition[0],
                                           object->position[1] - camera->eyePosition[1],
                                           object->position[2] - camera->eyePosition[2]);
            BuildDirectionUpOrientationMatrixF(transform,
                                               object->position[0] - camera->eyePosition[0],
                                               0,
                                               object->position[2] - camera->eyePosition[2],
                                               0,
                                               SHOCKWAVE_UP_AXIS,
                                               0);
            MultiplyMatrices4x4AliasSafe(transform, world, world);
            PackFloatMatrixToRspFixed(world,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(g_pAlternateDisplayListCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            SHOCKWAVE_ALPHA_MAX,
                            SHOCKWAVE_ALPHA_MAX,
                            SHOCKWAVE_ALPHA_MAX,
                            (u8)object->pulseOpacities[i]);
            gDPSetCombineMode(g_pAlternateDisplayListCursor++,
                              AREA_EXPLOSION_CC_TEXTURE_ALPHA,
                              AREA_EXPLOSION_CC_PASS);
            gSPTexture(g_pAlternateDisplayListCursor++,
                       SHOCKWAVE_PULSE_TEXTURE_SCALE,
                       SHOCKWAVE_PULSE_TEXTURE_SCALE,
                       0,
                       G_TX_RENDERTILE,
                       G_ON);
            gDPSetTileSize(g_pAlternateDisplayListCursor++,
                           SHOCKWAVE_DETAIL_TILE,
                           0,
                           0,
                           (AREA_EXPLOSION_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                           (AREA_EXPLOSION_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adShockwaveRingShell);
            break;
        case SHOCKWAVE_PULSE_OSCILLATING:
            gSPDisplayList(g_pAlternateDisplayListCursor++, object->pulseTextureSetups[i]);
            BuildScaleMatrix4x4(
                transform, object->pulseScales[i], object->pulseScales[i], object->pulseScales[i]);
            xAngle = GenerateBoundedGameRandom(SHOCKWAVE_RANDOM_ANGLE_BOUND);
            yAngle = GenerateBoundedGameRandom(SHOCKWAVE_RANDOM_ANGLE_BOUND);
            zAngle = GenerateBoundedGameRandom(SHOCKWAVE_RANDOM_ANGLE_BOUND);
            BuildClockwiseEulerZYXRotationMatrix(world, xAngle, yAngle, zAngle);
            MultiplyMatrices4x4AliasSafe(world, transform, transform);
            CopyMatrixWithAddedTranslation(transform,
                                           world,
                                           object->position[0] - camera->eyePosition[0],
                                           object->position[1] - camera->eyePosition[1],
                                           object->position[2] - camera->eyePosition[2]);
            BuildDirectionUpOrientationMatrixF(transform,
                                               object->position[0] - camera->eyePosition[0],
                                               0,
                                               object->position[2] - camera->eyePosition[2],
                                               0,
                                               SHOCKWAVE_UP_AXIS,
                                               0);
            MultiplyMatrices4x4AliasSafe(transform, world, world);
            PackFloatMatrixToRspFixed(world,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(g_pAlternateDisplayListCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            SHOCKWAVE_ALPHA_MAX,
                            SHOCKWAVE_ALPHA_MAX,
                            SHOCKWAVE_ALPHA_MAX,
                            (u8)object->pulseOpacities[i]);
            gDPSetCombineMode(g_pAlternateDisplayListCursor++,
                              AREA_EXPLOSION_CC_TEXTURE_ALPHA,
                              AREA_EXPLOSION_CC_PASS);
            gSPTexture(g_pAlternateDisplayListCursor++,
                       SHOCKWAVE_PULSE_TEXTURE_SCALE,
                       SHOCKWAVE_PULSE_TEXTURE_SCALE,
                       0,
                       G_TX_RENDERTILE,
                       G_ON);
            gDPSetTileSize(g_pAlternateDisplayListCursor++,
                           SHOCKWAVE_DETAIL_TILE,
                           0,
                           0,
                           (AREA_EXPLOSION_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                           (AREA_EXPLOSION_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionShell);
            break;
        }
    }
    if (object->pulsePhases[0] == SHOCKWAVE_PULSE_EXPANDING &&
        g_sPhysicsRaceConfiguration.mode != SHOCKWAVE_REDUCED_RACE_MODE &&
        g_nRaceLocalPlayerCount < SHOCKWAVE_REDUCED_PLAYER_COUNT) {
        gSPTexture(g_pAlternateDisplayListCursor++,
                   SHOCKWAVE_HALO_TEXTURE_SCALE,
                   SHOCKWAVE_HALO_TEXTURE_SCALE,
                   0,
                   G_TX_RENDERTILE,
                   G_ON);
        gDPLoadTextureTile_4b(g_pAlternateDisplayListCursor++,
                              g_abAreaExplosionTexture,
                              G_IM_FMT_I,
                              AREA_EXPLOSION_TEXTURE_WIDTH,
                              AREA_EXPLOSION_TEXTURE_HEIGHT,
                              0,
                              0,
                              AREA_EXPLOSION_TEXTURE_WIDTH - 1,
                              AREA_EXPLOSION_TEXTURE_HEIGHT - 1,
                              0,
                              G_TX_WRAP,
                              G_TX_WRAP,
                              AREA_EXPLOSION_TEXTURE_MASK,
                              AREA_EXPLOSION_TEXTURE_MASK,
                              G_TX_NOLOD,
                              G_TX_NOLOD);
        BuildScaleMatrix4x4(transform,
                            object->pulseScales[0] * 2,
                            object->pulseScales[0] * 2,
                            object->pulseScales[0] * 2);
        MultiplyMatrices4x4AliasSafe(transform, orientation, transform);
        CopyMatrixWithAddedTranslation(transform,
                                       world,
                                       object->position[0] - camera->eyePosition[0],
                                       object->position[1] - camera->eyePosition[1],
                                       object->position[2] - camera->eyePosition[2]);
        BuildDirectionUpOrientationMatrixF(transform,
                                           object->position[0] - camera->eyePosition[0],
                                           0,
                                           object->position[2] - camera->eyePosition[2],
                                           0,
                                           SHOCKWAVE_UP_AXIS,
                                           0);
        MultiplyMatrices4x4AliasSafe(transform, world, world);
        PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pAlternateDisplayListCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetRenderMode(g_pAlternateDisplayListCursor++, AREA_EXPLOSION_RENDER_MODE(ZMODE_DEC), 0);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionSetup);
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        SHOCKWAVE_HALO_GRAY,
                        SHOCKWAVE_HALO_GRAY,
                        SHOCKWAVE_HALO_GRAY,
                        (u8)object->pulseOpacities[0]);
        gDPSetCombineMode(g_pAlternateDisplayListCursor++,
                          AREA_EXPLOSION_CC_TINTED_ALPHA,
                          AREA_EXPLOSION_CC_PASS);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adShockwaveRingShell);
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
