#include "n64/scene/lensflarerender.h"

void RenderLensFlareSourceForView(LensFlareSource *source, s32 viewIndex, s32 *initialized) {
    f32 orientation[4][4];
    f32 transform[4][4];
    LensFlareView *view;
    const u8 *pixels;
    f32 x;
    f32 y;
    f32 radialDistance;
    f32 magnitudeX;
    f32 magnitudeY;
    s32 opacity;
    LensFlareGhostAtlasPrefix *atlas;

    atlas = &g_sLensFlareGhostAtlas;
    view = &source->views[viewIndex];
    if (view->projectedVisible) {
        if (!*initialized) {
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
            gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
            gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_NONE);
            gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++, 0, atlas->palette);
            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
            gDPSetCombineMode(
                g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
            gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++,
                                 G_CULL_FRONT | G_CULL_BACK | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                                     G_TEXTURE_GEN_LINEAR | G_LOD);
            gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++,
                               G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH);
            gSPTexture(g_pGraphicsCommandWriteCursor++,
                       LENS_FLARE_TEXTURE_SCALE,
                       LENS_FLARE_TEXTURE_SCALE,
                       0,
                       G_TX_RENDERTILE,
                       G_ON);
            *initialized = 1;
        }
        if (source->kind) {
            x = g_adRaceViewportRectangles[viewIndex].projectionOffset[0] +
                view->projected[0] * g_adRaceViewportRectangles[viewIndex].projectionScale[0];
            y = g_adRaceViewportRectangles[viewIndex].projectionOffset[1] -
                view->projected[1] * g_adRaceViewportRectangles[viewIndex].projectionScale[1];
            if (g_adRaceViewportRectangles[viewIndex].left - LENS_FLARE_CULL_MARGIN < x &&
                x < g_adRaceViewportRectangles[viewIndex].left +
                        g_adRaceViewportRectangles[viewIndex].width + LENS_FLARE_CULL_MARGIN &&
                g_adRaceViewportRectangles[viewIndex].top - LENS_FLARE_CULL_MARGIN < y &&
                y < g_adRaceViewportRectangles[viewIndex].top +
                        g_adRaceViewportRectangles[viewIndex].height + LENS_FLARE_CULL_MARGIN) {
                gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_NONE);
                gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                                 G_RM_XLU_SURF | Z_CMP | ZMODE_XLU,
                                 G_RM_XLU_SURF2 | Z_CMP | ZMODE_XLU);
                gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                                0,
                                0,
                                source->color[0],
                                source->color[1],
                                source->color[2],
                                (u32)(view->distanceFade * (f32)LENS_FLARE_ALPHA_MAX));
                gDPSetEnvColor(g_pGraphicsCommandWriteCursor++,
                               LENS_FLARE_ALPHA_MAX,
                               LENS_FLARE_ALPHA_MAX,
                               LENS_FLARE_ALPHA_MAX,
                               LENS_FLARE_ALPHA_MAX);
                gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
                gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, LENS_FLARE_PRIMITIVE_DEPTH, 0);
                if (source->kind == LENS_FLARE_HALO_WITH_GHOSTS) {
                    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                                      LENS_FLARE_CC_COLORED_HALO,
                                      LENS_FLARE_CC_COLORED_HALO);
                    pixels = g_abLensFlareHaloTextures[0];
                } else {
                    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                                      LENS_FLARE_CC_PLAIN_HALO,
                                      LENS_FLARE_CC_PLAIN_HALO);
                    pixels =
                        g_abLensFlareHaloTextures[0] + (source->kind - 1) * LENS_FLARE_HALO_BYTES;
                }
                gDPLoadTextureBlock_4b(g_pGraphicsCommandWriteCursor++,
                                       pixels,
                                       G_IM_FMT_I,
                                       LENS_FLARE_HALO_WIDTH,
                                       LENS_FLARE_HALO_HEIGHT,
                                       0,
                                       G_TX_CLAMP,
                                       G_TX_CLAMP,
                                       G_TX_NOMASK,
                                       G_TX_NOMASK,
                                       G_TX_NOLOD,
                                       G_TX_NOLOD);
                gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
                BuildDirectionUpOrientationMatrixF(
                    orientation, 0, 0, -1, view->up[0], view->up[1], view->up[2]);
                if (source->kind == LENS_FLARE_SMALL_HALO) {
                    BuildScaleMatrix4x4(transform,
                                        LENS_FLARE_SMALL_HALO_SCALE,
                                        LENS_FLARE_SMALL_HALO_SCALE,
                                        LENS_FLARE_SMALL_HALO_SCALE);
                    MultiplyMatrices4x4AliasSafe(orientation, transform, orientation);
                }
                CopyMatrixWithAddedTranslation(orientation, transform, x, y, 0);
                PackFloatMatrixToRspFixed(
                    transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
                gSPMatrix(g_pGraphicsCommandWriteCursor++,
                          &g_adMenuOrthographicProjection,
                          G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_PUSH);
                gSPMatrix(g_pGraphicsCommandWriteCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPVertex(g_pGraphicsCommandWriteCursor++, g_adLensFlareHaloVertices, 4, 0);
                gSP2Triangles(g_pGraphicsCommandWriteCursor++, 0, 1, 2, 0, 0, 2, 3, 0);
                gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_PROJECTION);
                gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_NONE);
                gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
                gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
                gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
                gDPSetCombineMode(
                    g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
            }
        }
        if (source->kind < LENS_FLARE_HALO_ONLY && view->visibility > 0) {
            magnitudeX = view->projected[0];
            magnitudeX = LENS_FLARE_ABS(magnitudeX);
            magnitudeY = view->projected[1];
            magnitudeY = LENS_FLARE_ABS(magnitudeY);
            radialDistance = LENS_FLARE_RADIAL_DISTANCE(magnitudeX, magnitudeY);
            opacity = 0;
            if ((f32)LENS_FLARE_ALPHA_MAX - radialDistance * LENS_FLARE_GHOST_FALLOFF >= 0) {
                f32 ghostDistance;

                magnitudeX = view->projected[0];
                magnitudeX = LENS_FLARE_ABS(magnitudeX);
                magnitudeY = view->projected[1];
                magnitudeY = LENS_FLARE_ABS(magnitudeY);
                ghostDistance = LENS_FLARE_RADIAL_DISTANCE(magnitudeX, magnitudeY);
                opacity =
                    (s32)(((f32)LENS_FLARE_ALPHA_MAX - ghostDistance * LENS_FLARE_GHOST_FALLOFF) *
                          view->visibility * view->distanceFade * LENS_FLARE_VISIBILITY_SCALE);
            }
            RenderLensFlareGhostSprite(LENS_FLARE_FIRST_GHOST_AXIS,
                                       atlas->wideGhost,
                                       view->projected[0],
                                       view->projected[1],
                                       opacity,
                                       LENS_FLARE_WIDE_GHOST_WIDTH,
                                       LENS_FLARE_WIDE_GHOST_HEIGHT,
                                       viewIndex);
            RenderLensFlareGhostSprite(LENS_FLARE_SECOND_GHOST_AXIS,
                                       atlas->smallGhost,
                                       view->projected[0],
                                       view->projected[1],
                                       opacity,
                                       LENS_FLARE_SMALL_GHOST_WIDTH,
                                       LENS_FLARE_SMALL_GHOST_HEIGHT,
                                       viewIndex);
            RenderLensFlareGhostSprite(LENS_FLARE_THIRD_GHOST_AXIS,
                                       atlas->tallGhost,
                                       view->projected[0],
                                       view->projected[1],
                                       opacity,
                                       LENS_FLARE_TALL_GHOST_WIDTH,
                                       LENS_FLARE_TALL_GHOST_HEIGHT,
                                       viewIndex);
            RenderLensFlareGhostSprite(LENS_FLARE_FOURTH_GHOST_AXIS,
                                       atlas->largeGhost,
                                       view->projected[0],
                                       view->projected[1],
                                       opacity,
                                       LENS_FLARE_LARGE_GHOST_WIDTH,
                                       LENS_FLARE_LARGE_GHOST_HEIGHT,
                                       viewIndex);
            RenderLensFlareGhostSprite(LENS_FLARE_FIFTH_GHOST_AXIS,
                                       atlas->wideGhost,
                                       view->projected[0],
                                       view->projected[1],
                                       opacity,
                                       LENS_FLARE_WIDE_GHOST_WIDTH,
                                       LENS_FLARE_WIDE_GHOST_HEIGHT,
                                       viewIndex);
            RenderLensFlareGhostSprite(LENS_FLARE_SIXTH_GHOST_AXIS,
                                       atlas->smallGhost,
                                       view->projected[0],
                                       view->projected[1],
                                       opacity,
                                       LENS_FLARE_SMALL_GHOST_WIDTH,
                                       LENS_FLARE_SMALL_GHOST_HEIGHT,
                                       viewIndex);
            if (source->kind == LENS_FLARE_HALO_WITH_GHOSTS) {
                magnitudeX = view->projected[0];
                magnitudeX = LENS_FLARE_ABS(magnitudeX);
                magnitudeY = view->projected[1];
                magnitudeY = LENS_FLARE_ABS(magnitudeY);
                radialDistance = LENS_FLARE_RADIAL_DISTANCE(magnitudeX, magnitudeY);
                opacity = 0;
                if ((f32)LENS_FLARE_ALPHA_MAX - radialDistance * LENS_FLARE_FLASH_FALLOFF >= 0) {
                    f32 flashDistance;

                    magnitudeX = view->projected[0];
                    magnitudeX = LENS_FLARE_ABS(magnitudeX);
                    magnitudeY = view->projected[1];
                    magnitudeY = LENS_FLARE_ABS(magnitudeY);
                    flashDistance = LENS_FLARE_RADIAL_DISTANCE(magnitudeX, magnitudeY);
                    opacity =
                        (s32)(((f32)LENS_FLARE_ALPHA_MAX -
                               flashDistance * LENS_FLARE_FLASH_FALLOFF) *
                              view->visibility * view->distanceFade * LENS_FLARE_VISIBILITY_SCALE);
                }
                SetCameraViewOverlayColor((source->color[0] >> LENS_FLARE_FLASH_COLOR_SHIFT) +
                                              LENS_FLARE_FLASH_COLOR_BASE,
                                          (source->color[1] >> LENS_FLARE_FLASH_COLOR_SHIFT) +
                                              LENS_FLARE_FLASH_COLOR_BASE,
                                          (source->color[2] >> LENS_FLARE_FLASH_COLOR_SHIFT) +
                                              LENS_FLARE_FLASH_COLOR_BASE,
                                          opacity);
            }
        }
    }
}
