#include "n64/scene/scenebillboard.h"

#include "n64/graphics/matrix.h"
#include "n64/runtime/graphicsmemory.h"

void RenderCameraFacingSceneBillboard(RacerCameraState *camera,
                                      CameraFacingSceneBillboard *object,
                                      s32 bufferIndex) {
    f32 orientation[4][4];
    f32 scaled[4][4];

    object->displayListStart = g_pAlternateDisplayListCursor;
    BuildDirectionUpOrientationMatrixF(orientation,
                                       camera->targetPosition[0] - camera->eyePosition[0],
                                       camera->targetPosition[1] - camera->eyePosition[1],
                                       camera->targetPosition[2] - camera->eyePosition[2],
                                       camera->upVector[0],
                                       camera->upVector[1],
                                       camera->upVector[2]);
    BuildScaleMatrix4x4(scaled, object->scale[0], object->scale[1], object->scale[2]);
    MultiplyMatrices4x4AliasSafe(scaled, orientation, scaled);
    CopyMatrixWithAddedTranslation(scaled,
                                   orientation,
                                   object->position[0] - camera->eyePosition[0],
                                   object->position[1] - camera->eyePosition[1],
                                   object->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(orientation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adCameraBillboardSetup);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    object->color[0],
                    object->color[1],
                    object->color[2],
                    object->color[3]);
    gDPLoadTextureTile_4b(g_pAlternateDisplayListCursor++,
                          object->texture,
                          G_IM_FMT_I,
                          SCENE_BILLBOARD_TEXTURE_WIDTH,
                          SCENE_BILLBOARD_TEXTURE_HEIGHT,
                          0,
                          0,
                          SCENE_BILLBOARD_TEXTURE_WIDTH - 1,
                          SCENE_BILLBOARD_TEXTURE_HEIGHT - 1,
                          0,
                          G_TX_WRAP,
                          G_TX_WRAP,
                          SCENE_BILLBOARD_TEXTURE_MASK,
                          SCENE_BILLBOARD_TEXTURE_MASK,
                          G_TX_NOLOD,
                          G_TX_NOLOD);
    gDPSetTextureImage(g_pAlternateDisplayListCursor++,
                       G_IM_FMT_I,
                       G_IM_SIZ_16b,
                       1,
                       g_abCameraBillboardDetailTexture);
    gDPSetTile(g_pAlternateDisplayListCursor++,
               G_IM_FMT_I,
               G_IM_SIZ_16b,
               0,
               SCENE_BILLBOARD_DETAIL_TMEM,
               G_TX_LOADTILE,
               0,
               G_TX_WRAP,
               SCENE_BILLBOARD_TEXTURE_MASK,
               G_TX_NOLOD,
               G_TX_WRAP,
               SCENE_BILLBOARD_TEXTURE_MASK,
               G_TX_NOLOD);
    gDPLoadSync(g_pAlternateDisplayListCursor++);
    gDPLoadBlock(g_pAlternateDisplayListCursor++,
                 G_TX_LOADTILE,
                 0,
                 0,
                 SCENE_BILLBOARD_DETAIL_LOAD_LAST,
                 SCENE_BILLBOARD_DETAIL_DXT);
    gDPPipeSync(g_pAlternateDisplayListCursor++);
    gDPSetTile(g_pAlternateDisplayListCursor++,
               G_IM_FMT_I,
               G_IM_SIZ_4b,
               SCENE_BILLBOARD_DETAIL_LINE,
               SCENE_BILLBOARD_DETAIL_TMEM,
               SCENE_BILLBOARD_DETAIL_TILE,
               0,
               G_TX_WRAP,
               SCENE_BILLBOARD_TEXTURE_MASK,
               G_TX_NOLOD,
               G_TX_WRAP,
               SCENE_BILLBOARD_TEXTURE_MASK,
               G_TX_NOLOD);
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   SCENE_BILLBOARD_DETAIL_TILE,
                   0,
                   0,
                   (SCENE_BILLBOARD_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                   (SCENE_BILLBOARD_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adCameraBillboardGeometry);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
