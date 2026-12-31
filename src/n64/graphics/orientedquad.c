#include "n64/graphics/matrix.h"
#include "n64/graphics/raceviewport.h"
#include "n64/graphics/texturequad.h"
#include "n64/runtime/graphicsmemory.h"

enum { CI8_QUAD_VERTEX_COUNT = 4, CI8_QUAD_ALLOCATED_VERTICES = 8, CI8_QUAD_TEXEL_SHIFT = 7 };

void DrawCi8TextureOrientedQuad(Ci8Texture *texture,
                                s32 x,
                                s32 y,
                                f32 angle,
                                s32 offsetX,
                                s32 offsetY,
                                s32 targetX,
                                s32 targetY) {
    f32 transform[4][4];
    Vtx *vertices;

    gDPLoadTextureBlock(g_pGraphicsCommandWriteCursor++,
                        texture->data + texture->pixelOffset,
                        G_IM_FMT_CI,
                        G_IM_SIZ_8b,
                        texture->width,
                        texture->height,
                        0,
                        G_TX_CLAMP,
                        G_TX_CLAMP,
                        G_TX_NOMASK,
                        G_TX_NOMASK,
                        G_TX_NOLOD,
                        G_TX_NOLOD);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if (targetX < 0 || targetY < 0) {
        BuildZRotationMatrixDegrees(transform, angle);
    } else {
        BuildDirectionUpOrientationMatrixF(transform, 0, 0, -1, x - targetX, y - targetY, 0);
    }
    CopyMatrixWithAddedTranslation(transform, transform, x, y, 0);
    PackFloatMatrixToRspFixed(transform,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
    vertices = (Vtx *)g_pAlternateDisplayListCursor;
    vertices[0].v.ob[0] = -(s32)texture->width / 2 + offsetX;
    vertices[0].v.ob[1] = -(s32)texture->height / 2 + offsetY;
    vertices[0].v.ob[2] = 0;
    vertices[0].v.tc[0] = 0;
    vertices[0].v.tc[1] = 0;
    vertices[1].v.ob[0] = texture->width / 2 + offsetX;
    vertices[1].v.ob[1] = -(s32)texture->height / 2 + offsetY;
    vertices[1].v.ob[2] = 0;
    vertices[1].v.tc[0] = texture->width << CI8_QUAD_TEXEL_SHIFT;
    vertices[1].v.tc[1] = 0;
    vertices[2].v.ob[0] = -(s32)texture->width / 2 + offsetX;
    vertices[2].v.ob[1] = texture->height / 2 + offsetY;
    vertices[2].v.ob[2] = 0;
    vertices[2].v.tc[0] = 0;
    vertices[2].v.tc[1] = texture->height << CI8_QUAD_TEXEL_SHIFT;
    vertices[3].v.ob[0] = texture->width / 2 + offsetX;
    vertices[3].v.ob[1] = texture->height / 2 + offsetY;
    vertices[3].v.ob[2] = 0;
    vertices[3].v.tc[0] = texture->width << CI8_QUAD_TEXEL_SHIFT;
    vertices[3].v.tc[1] = texture->height << CI8_QUAD_TEXEL_SHIFT;
    g_pAlternateDisplayListCursor = (Gfx *)(vertices + CI8_QUAD_ALLOCATED_VERTICES);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adMenuOrthographicProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_PUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, CI8_QUAD_VERTEX_COUNT, 0);
    gSP2Triangles(g_pGraphicsCommandWriteCursor++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_PROJECTION);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
}
