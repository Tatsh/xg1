#include "n64/effect/spinningblast.h"

void RenderSpinningAreaBlast(RacerCameraState *camera, AreaExplosion *effect, s32 bufferIndex) {
    AreaExplosion *object = effect;
    f32 orientation[4][4];
    f32 world[4][4];
    Mtx reflectionMatrix;
    s32 opacity;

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
                       (-(u32)object->texturePhase << AREA_EXPLOSION_SCROLL_SHIFT) &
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
                                               SPINNING_BLAST_HALO_UP_Y,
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
                       ((u32)object->texturePhase << AREA_EXPLOSION_SCROLL_SHIFT) &
                           AREA_EXPLOSION_SCROLL_MASK,
                       (AREA_EXPLOSION_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (AREA_EXPLOSION_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        BuildClockwiseEulerZYXRotationMatrix(
            world, 0, -(object->expansionWeight * SPINNING_BLAST_ROTATION_SCALE), 0);
        BuildScaleMatrix4x4(orientation, object->radius, object->radius, object->radius);
        MultiplyMatrices4x4AliasSafe(world, orientation, orientation);
        CopyMatrixWithAddedTranslation(orientation,
                                       world,
                                       effect->position[0] - camera->eyePosition[0],
                                       effect->position[1] - camera->eyePosition[1],
                                       effect->position[2] - camera->eyePosition[2]);
        BuildDirectionUpOrientationMatrixF(orientation,
                                           effect->position[0] - camera->eyePosition[0],
                                           0,
                                           effect->position[2] - camera->eyePosition[2],
                                           0,
                                           SPINNING_BLAST_SHELL_UP_Y,
                                           0);
        MultiplyMatrices4x4AliasSafe(orientation, world, world);
        PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pAlternateDisplayListCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        if (g_sPhysicsRaceConfiguration.mode != AREA_EXPLOSION_REDUCED_MODE &&
            g_nRaceLocalPlayerCount < AREA_EXPLOSION_REDUCED_PLAYER_COUNT) {
            opacity = (s32)((u32)object->shellOpacity * 2);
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
                           ((u32)object->texturePhase << AREA_EXPLOSION_SCROLL_SHIFT) &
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
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adSpinningAreaBlastShell);
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
