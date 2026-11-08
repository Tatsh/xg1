#include "areaexplosion.h"

/* @stub Exact instruction matching and subtype storage remain unfinished. */
void RenderAreaExplosionWithDebris(RacerCameraState *camera,
                                   AreaExplosion *object,
                                   s32 bufferIndex) {
    f32 orientation[4][4];
    f32 world[4][4];
    f32 debrisScale[4][4];
    f32 spin[4][4];
    Mtx reflectionMatrix;
    f32 xAngle;
    f32 yAngle;
    f32 zAngle;
    s32 opacity;
    s32 i;

    object->displayListStart = g_pAlternateDisplayListCursor;
    if (object->shellPhase != AREA_EXPLOSION_SHELL_FINISHED) {
        gSPTexture(g_pAlternateDisplayListCursor++,
                   AREA_EXPLOSION_TEXTURE_SCALE,
                   AREA_EXPLOSION_TEXTURE_SCALE,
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
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       G_TX_RENDERTILE,
                       0,
                       (-object->texturePhase << AREA_EXPLOSION_SCROLL_SHIFT) &
                           AREA_EXPLOSION_SCROLL_MASK,
                       (AREA_EXPLOSION_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (AREA_EXPLOSION_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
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
        if (g_sPhysicsRaceConfiguration.mode != AREA_EXPLOSION_REDUCED_MODE &&
            g_nRaceLocalPlayerCount < AREA_EXPLOSION_REDUCED_PLAYER_COUNT) {
            BuildScaleMatrix4x4(
                orientation, object->radius * 2, object->radius * 2, object->radius * 2);
            CopyMatrixWithAddedTranslation(orientation,
                                           world,
                                           object->position[0] - camera->eyePosition[0],
                                           object->position[1] - camera->eyePosition[1],
                                           object->position[2] - camera->eyePosition[2]);
            BuildDirectionUpOrientationMatrixF(orientation,
                                               object->position[0] - camera->eyePosition[0],
                                               0,
                                               object->position[2] - camera->eyePosition[2],
                                               0,
                                               1.0f,
                                               0);
            MultiplyMatrices4x4AliasSafe(orientation, world, world);
            PackFloatMatrixToRspFixed(world,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(g_pAlternateDisplayListCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetRenderMode(
                g_pAlternateDisplayListCursor++, AREA_EXPLOSION_RENDER_MODE(ZMODE_DEC), 0);
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            AREA_EXPLOSION_HALO_COLOR,
                            AREA_EXPLOSION_HALO_COLOR,
                            AREA_EXPLOSION_HALO_COLOR,
                            (u8)object->shellOpacity);
            gDPSetCombineMode(g_pAlternateDisplayListCursor++,
                              AREA_EXPLOSION_CC_TINTED_ALPHA,
                              AREA_EXPLOSION_CC_PASS);
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionShell);
        }
        gDPSetRenderMode(g_pAlternateDisplayListCursor++, AREA_EXPLOSION_RENDER_MODE(ZMODE_XLU), 0);
        gSPDisplayList(g_pAlternateDisplayListCursor++, object->shellModel);
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       G_TX_RENDERTILE,
                       0,
                       (object->texturePhase << AREA_EXPLOSION_SCROLL_SHIFT) &
                           AREA_EXPLOSION_SCROLL_MASK,
                       (AREA_EXPLOSION_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (AREA_EXPLOSION_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        xAngle = GenerateBoundedGameRandom(AREA_EXPLOSION_RANDOM_ANGLE_BOUND);
        yAngle = GenerateBoundedGameRandom(AREA_EXPLOSION_RANDOM_ANGLE_BOUND);
        zAngle = GenerateBoundedGameRandom(AREA_EXPLOSION_RANDOM_ANGLE_BOUND);
        BuildClockwiseEulerZYXRotationMatrix(world, xAngle, yAngle, zAngle);
        BuildScaleMatrix4x4(orientation, object->radius, object->radius, object->radius);
        MultiplyMatrices4x4AliasSafe(world, orientation, orientation);
        CopyMatrixWithAddedTranslation(orientation,
                                       world,
                                       object->position[0] - camera->eyePosition[0],
                                       object->position[1] - camera->eyePosition[1],
                                       object->position[2] - camera->eyePosition[2]);
        BuildDirectionUpOrientationMatrixF(orientation,
                                           object->position[0] - camera->eyePosition[0],
                                           0,
                                           object->position[2] - camera->eyePosition[2],
                                           0,
                                           1.0f,
                                           0);
        MultiplyMatrices4x4AliasSafe(orientation, world, world);
        PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pAlternateDisplayListCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        if (g_sPhysicsRaceConfiguration.mode != AREA_EXPLOSION_REDUCED_MODE &&
            g_nRaceLocalPlayerCount < AREA_EXPLOSION_REDUCED_PLAYER_COUNT) {
            opacity = object->shellOpacity * 2;
            if (opacity >= AREA_EXPLOSION_ALPHA_MAX + 1) {
                opacity = AREA_EXPLOSION_ALPHA_MAX;
            }
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            AREA_EXPLOSION_ALPHA_MAX,
                            AREA_EXPLOSION_ALPHA_MAX,
                            AREA_EXPLOSION_ALPHA_MAX,
                            opacity);
            gDPSetCombineMode(g_pAlternateDisplayListCursor++,
                              AREA_EXPLOSION_CC_TINTED_ALPHA,
                              AREA_EXPLOSION_CC_PASS);
            gSPTexture(g_pAlternateDisplayListCursor++,
                       AREA_EXPLOSION_DETAIL_TEXTURE_SCALE,
                       AREA_EXPLOSION_DETAIL_TEXTURE_SCALE,
                       0,
                       G_TX_RENDERTILE,
                       G_ON);
            gDPSetTileSize(g_pAlternateDisplayListCursor++,
                           AREA_EXPLOSION_DETAIL_TILE,
                           (object->texturePhase << AREA_EXPLOSION_SCROLL_SHIFT) &
                               AREA_EXPLOSION_SCROLL_MASK,
                           0,
                           (AREA_EXPLOSION_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                           (AREA_EXPLOSION_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionDetail);
        }
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        AREA_EXPLOSION_ALPHA_MAX,
                        AREA_EXPLOSION_ALPHA_MAX,
                        AREA_EXPLOSION_ALPHA_MAX,
                        (u8)object->shellOpacity);
        gDPSetCombineMode(g_pAlternateDisplayListCursor++,
                          AREA_EXPLOSION_CC_TEXTURE_ALPHA,
                          AREA_EXPLOSION_CC_PASS);
        gSPTexture(g_pAlternateDisplayListCursor++,
                   AREA_EXPLOSION_SHELL_TEXTURE_SCALE,
                   AREA_EXPLOSION_SHELL_TEXTURE_SCALE,
                   0,
                   G_TX_RENDERTILE,
                   G_ON);
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       AREA_EXPLOSION_DETAIL_TILE,
                       0,
                       0,
                       (AREA_EXPLOSION_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (AREA_EXPLOSION_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        if (object->kind <= AREA_EXPLOSION_TRIPLE_SHELL_LAST &&
            object->kind >= AREA_EXPLOSION_TRIPLE_SHELL_FIRST) {
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionTripleShellFirst);
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionTripleShellSecond);
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionTripleShellThird);
        } else {
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adAreaExplosionShell);
        }
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    if (g_sPhysicsRaceConfiguration.mode != AREA_EXPLOSION_REDUCED_MODE &&
        g_nRaceLocalPlayerCount < AREA_EXPLOSION_REDUCED_PLAYER_COUNT &&
        object->debrisPhase != AREA_EXPLOSION_DEBRIS_FINISHED) {
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adAreaExplosionDebrisSetup);
        gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++,
                             G_CULL_BACK | G_CULL_FRONT | G_TEXTURE_GEN);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, AREA_EXPLOSION_RENDER_MODE(ZMODE_XLU), 0);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        AREA_EXPLOSION_ALPHA_MAX,
                        AREA_EXPLOSION_ALPHA_MAX,
                        0,
                        (u8)object->debrisOpacity);
        BuildScaleMatrix4x4(debrisScale,
                            object->maximumRadius * AREA_EXPLOSION_DEBRIS_SCALE,
                            object->maximumRadius * AREA_EXPLOSION_DEBRIS_SCALE,
                            object->maximumRadius * AREA_EXPLOSION_DEBRIS_SCALE);
        BuildYRotationMatrixDegrees(spin, object->texturePhase);
        for (i = 0; i < AREA_EXPLOSION_DEBRIS_COUNT; i++) {
            BuildClockwiseEulerZYXRotationMatrix(orientation,
                                                 object->debrisAngles[i][0],
                                                 object->debrisAngles[i][1],
                                                 object->debrisAngles[i][2]);
            MultiplyMatrices4x4AliasSafe(debrisScale, orientation, orientation);
            CopyMatrixWithAddedTranslation(orientation,
                                           world,
                                           object->debrisPositions[i][0] - object->position[0],
                                           object->debrisPositions[i][1] - object->position[1],
                                           object->debrisPositions[i][2] - object->position[2]);
            MultiplyMatrices4x4AliasSafe(world, spin, orientation);
            CopyMatrixWithAddedTranslation(orientation,
                                           world,
                                           object->position[0] - camera->eyePosition[0],
                                           object->position[1] - camera->eyePosition[1],
                                           object->position[2] - camera->eyePosition[2]);
            PackFloatMatrixToRspFixed(world,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, object->debrisModels[i]);
        }
    }
}
