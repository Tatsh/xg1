#include "n64/weapon/guidedprojectilerender.h"

#include "common/random.h"

void RenderTrackGuidedAreaProjectile(RacerCameraState *camera,
                                     TrackGuidedAreaProjectilePrefix *object,
                                     s32 bufferIndex) {
    f32 transform[4][4], orientation[4][4], translated[4][4];
    Mtx reflectionMatrix;
    s32 i, historyIndex, alpha, scroll, frame;
    f32 scale;
    f32 *lateral, *up;

    object->displayList = g_pAlternateDisplayListCursor;
    lateral = object->path.sampleLateralDirections[object->path.activeSample];
    up = object->path.sampleUpVectors[object->path.activeSample];
    guLookAtReflect(&reflectionMatrix,
                    &object->reflections[bufferIndex],
                    0,
                    0,
                    0,
                    lateral[0],
                    lateral[1],
                    lateral[2],
                    up[0],
                    up[1],
                    up[2]);
    gSPLookAt(g_pAlternateDisplayListCursor++, &object->reflections[bufferIndex]);
    gSPTexture(g_pAlternateDisplayListCursor++,
               GUIDED_PROJECTILE_TEXTURE_SCALE,
               GUIDED_PROJECTILE_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    frame = GenerateBoundedGameRandom(GUIDED_PROJECTILE_TEXTURE_FRAMES);
    gDPLoadTextureBlock(g_pAlternateDisplayListCursor++,
                        g_abWeaponImpactColorFrames[frame],
                        G_IM_FMT_RGBA,
                        G_IM_SIZ_16b,
                        GUIDED_PROJECTILE_TEXTURE_WIDTH,
                        GUIDED_PROJECTILE_TEXTURE_HEIGHT,
                        0,
                        G_TX_WRAP,
                        G_TX_WRAP,
                        GUIDED_PROJECTILE_TEXTURE_MASK,
                        GUIDED_PROJECTILE_TEXTURE_MASK,
                        G_TX_NOLOD,
                        G_TX_NOLOD);
    gDPSetTextureImage(g_pAlternateDisplayListCursor++,
                       G_IM_FMT_I,
                       G_IM_SIZ_16b,
                       1,
                       g_abWeaponImpactAlphaFrames[frame]);
    gDPSetTile(g_pAlternateDisplayListCursor++,
               G_IM_FMT_I,
               G_IM_SIZ_16b,
               0,
               GUIDED_PROJECTILE_DETAIL_TMEM,
               G_TX_LOADTILE,
               0,
               G_TX_WRAP,
               GUIDED_PROJECTILE_TEXTURE_MASK,
               G_TX_NOLOD,
               G_TX_WRAP,
               GUIDED_PROJECTILE_TEXTURE_MASK,
               G_TX_NOLOD);
    gDPLoadSync(g_pAlternateDisplayListCursor++);
    gDPLoadBlock(g_pAlternateDisplayListCursor++,
                 G_TX_LOADTILE,
                 0,
                 0,
                 GUIDED_PROJECTILE_DETAIL_LAST,
                 GUIDED_PROJECTILE_DETAIL_DXT);
    gDPPipeSync(g_pAlternateDisplayListCursor++);
    gDPSetTile(g_pAlternateDisplayListCursor++,
               G_IM_FMT_I,
               G_IM_SIZ_4b,
               GUIDED_PROJECTILE_DETAIL_LINE,
               GUIDED_PROJECTILE_DETAIL_TMEM,
               GUIDED_PROJECTILE_DETAIL_TILE,
               0,
               G_TX_WRAP,
               GUIDED_PROJECTILE_TEXTURE_MASK,
               G_TX_NOLOD,
               G_TX_WRAP,
               GUIDED_PROJECTILE_TEXTURE_MASK,
               G_TX_NOLOD);
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   GUIDED_PROJECTILE_DETAIL_TILE,
                   0,
                   0,
                   GUIDED_PROJECTILE_TILE_LAST,
                   GUIDED_PROJECTILE_TILE_LAST);
    historyIndex = object->historyPhase >> 1;
    scale = object->scale;
    scroll = object->textureScroll;
    alpha = GUIDED_PROJECTILE_ALPHA_FIRST;
    for (i = 0; i < GUIDED_PROJECTILE_HISTORY_COUNT; i++) {
        BuildScaleMatrix4x4(transform, scale, scale, scale);
        BuildDirectionUpOrientationMatrixF(orientation,
                                           object->historyDirections[historyIndex][0],
                                           object->historyDirections[historyIndex][1],
                                           object->historyDirections[historyIndex][2],
                                           -object->historyUpVectors[historyIndex][0],
                                           -object->historyUpVectors[historyIndex][1],
                                           -object->historyUpVectors[historyIndex][2]);
        MultiplyMatrices4x4AliasSafe(transform, orientation, transform);
        CopyMatrixWithAddedTranslation(
            transform,
            translated,
            object->historyPositions[historyIndex][0] - camera->eyePosition[0],
            object->historyPositions[historyIndex][1] - camera->eyePosition[1],
            object->historyPositions[historyIndex][2] - camera->eyePosition[2]);
        PackFloatMatrixToRspFixed(translated,
                                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pAlternateDisplayListCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adGuidedProjectileMaterial);
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       G_TX_RENDERTILE,
                       scroll,
                       scroll,
                       GUIDED_PROJECTILE_TILE_LAST,
                       GUIDED_PROJECTILE_TILE_LAST);
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       GUIDED_PROJECTILE_DETAIL_TILE,
                       scroll,
                       scroll,
                       GUIDED_PROJECTILE_TILE_LAST,
                       GUIDED_PROJECTILE_TILE_LAST);
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        GUIDED_PROJECTILE_ALPHA_FIRST,
                        GUIDED_PROJECTILE_ALPHA_FIRST,
                        GUIDED_PROJECTILE_ALPHA_FIRST,
                        alpha);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adGuidedProjectileMesh);
        historyIndex--;
        if (historyIndex < 0) {
            historyIndex = GUIDED_PROJECTILE_HISTORY_COUNT - 1;
        }
        scale *= g_dGuidedProjectileScaleDecay;
        scroll += GUIDED_PROJECTILE_SCROLL_STEP;
        alpha -= GUIDED_PROJECTILE_ALPHA_STEP;
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
