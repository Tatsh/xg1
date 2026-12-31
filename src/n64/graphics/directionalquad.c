#include "n64/graphics/directionalquad.h"

void RenderDirectionalTexturedSceneQuad(RaceViewportCameraCandidate *camera,
                                        SceneObject *sceneObject,
                                        s32 bufferIndex) {
    DirectionalTexturedSceneQuad *object = (DirectionalTexturedSceneQuad *)sceneObject;
    f32 transform[4][4], orientation[4][4];
    f32(*scaled)[4];

    object->renderable.displayListStart = g_pAlternateDisplayListCursor;
    gSPFogPosition(
        g_pAlternateDisplayListCursor++, DIRECTIONAL_QUAD_FOG_NEAR, DIRECTIONAL_QUAD_FOG_FAR);
    if (object->cachedRenderFrame != g_dwRaceHudRenderFrameCounter) {
        object->cachedRenderFrame = g_dwRaceHudRenderFrameCounter;
        BuildScaleMatrix4x4(
            object->scaleMatrix, object->scale[0], object->scale[1], object->scale[2]);
    }
    if (g_nSceneObjectDetachedAllocation) {
        BuildYRotationMatrixDegrees(transform, DIRECTIONAL_QUAD_ROTATION);
        MultiplyMatrices4x4AliasSafe(object->scaleMatrix, transform, orientation);
        BuildXRotationMatrixDegrees(transform, DIRECTIONAL_QUAD_ROTATION);
        MultiplyMatrices4x4AliasSafe(orientation, transform, orientation);
        BuildZRotationMatrixDegrees(transform, DIRECTIONAL_QUAD_ROTATION);
        MultiplyMatrices4x4AliasSafe(orientation, transform, orientation);
        BuildDirectionUpOrientationMatrixF(
            transform,
            object->direction[0],
            object->direction[1],
            object->direction[2],
            object->renderable.position[0] - camera->view.eyePosition[0],
            object->renderable.position[1] - camera->view.eyePosition[1],
            object->renderable.position[2] - camera->view.eyePosition[2]);
        scaled = orientation;
    } else {
        BuildDirectionUpOrientationMatrixF(
            transform,
            object->renderable.position[0] - camera->view.eyePosition[0],
            0,
            object->renderable.position[2] - camera->view.eyePosition[2],
            object->direction[0],
            object->direction[1],
            object->direction[2]);
        scaled = object->scaleMatrix;
    }
    MultiplyMatrices4x4AliasSafe(scaled, transform, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   orientation,
                                   object->renderable.position[0] - camera->view.eyePosition[0],
                                   object->renderable.position[1] - camera->view.eyePosition[1],
                                   object->renderable.position[2] - camera->view.eyePosition[2]);
    PackFloatMatrixToRspFixed(orientation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adDirectionalQuadSetup);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    object->color[0],
                    object->color[1],
                    object->color[2],
                    DIRECTIONAL_QUAD_ALPHA);
    gDPLoadTextureBlock(g_pAlternateDisplayListCursor++,
                        object->colorTexture,
                        G_IM_FMT_RGBA,
                        G_IM_SIZ_16b,
                        DIRECTIONAL_QUAD_WIDTH,
                        DIRECTIONAL_QUAD_HEIGHT,
                        0,
                        G_TX_WRAP,
                        G_TX_WRAP,
                        DIRECTIONAL_QUAD_MASK_S,
                        DIRECTIONAL_QUAD_MASK_T,
                        G_TX_NOLOD,
                        G_TX_NOLOD);
    gDPSetTextureImage(
        g_pAlternateDisplayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, object->detailTexture);
    gDPSetTile(g_pAlternateDisplayListCursor++,
               G_IM_FMT_I,
               G_IM_SIZ_16b,
               0,
               DIRECTIONAL_QUAD_DETAIL_TMEM,
               G_TX_LOADTILE,
               0,
               G_TX_WRAP,
               DIRECTIONAL_QUAD_MASK_T,
               G_TX_NOLOD,
               G_TX_WRAP,
               DIRECTIONAL_QUAD_MASK_S,
               G_TX_NOLOD);
    gDPLoadSync(g_pAlternateDisplayListCursor++);
    gDPLoadBlock(g_pAlternateDisplayListCursor++,
                 G_TX_LOADTILE,
                 0,
                 0,
                 DIRECTIONAL_QUAD_DETAIL_LOAD_LAST,
                 DIRECTIONAL_QUAD_DETAIL_DXT);
    gDPPipeSync(g_pAlternateDisplayListCursor++);
    gDPSetTile(g_pAlternateDisplayListCursor++,
               G_IM_FMT_I,
               G_IM_SIZ_4b,
               DIRECTIONAL_QUAD_DETAIL_LINE,
               DIRECTIONAL_QUAD_DETAIL_TMEM,
               DIRECTIONAL_QUAD_DETAIL_TILE,
               0,
               G_TX_WRAP,
               DIRECTIONAL_QUAD_MASK_T,
               G_TX_NOLOD,
               G_TX_WRAP,
               DIRECTIONAL_QUAD_MASK_S,
               G_TX_NOLOD);
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   DIRECTIONAL_QUAD_DETAIL_TILE,
                   0,
                   0,
                   (DIRECTIONAL_QUAD_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                   (DIRECTIONAL_QUAD_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
    gSPVertex(
        g_pAlternateDisplayListCursor++, g_adDirectionalQuadVertices, DIRECTIONAL_QUAD_VERTICES, 0);
    gSP2Triangles(g_pAlternateDisplayListCursor++, 0, 1, 2, 0, 0, 2, 3, 0);
    gSPFogPosition(g_pAlternateDisplayListCursor++, camera->fogStart, DIRECTIONAL_QUAD_FOG_FAR);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
