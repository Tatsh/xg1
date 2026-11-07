#include "n64/drafts/framebuffertiles.h"

#include "gu.h"
#include "n64/drafts/fullracehud.h"
#include "n64/drafts/raceviewport.h"
#include "os.h"

void RenderFramebufferTileTransition(void) {
    u32 *transform;
    s32 vertexIndex = 0;
    Vtx *vertices;
    s32 row;
    s32 column;
    s32 textureS;
    s32 textureT;
    s32 left;
    s32 top;
    s32 loadWidth;
    s32 loadHeight;

    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetColorImage(g_pGraphicsCommandWriteCursor++,
                     G_IM_FMT_RGBA,
                     G_IM_SIZ_16b,
                     FRAMEBUFFER_TILE_SCREEN_WIDTH,
                     g_pRaceColorBuffer);
    gDPSetDepthImage(g_pGraphicsCommandWriteCursor++, g_pRaceDepthBuffer);
    if (g_pFramebufferTileTransition->buildTransform) {
        transform =
            g_pFramebufferTileTransition->buildTransform(g_nFramebufferTileTransitionProgress);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  osVirtualToPhysical(&g_sMenuPerspectiveViewProjection),
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  osVirtualToPhysical(transform),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, g_wMenuPerspectiveNormalization);
    } else {
        transform = (u32 *)&g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
        guOrtho(transform,
                0.0f,
                FRAMEBUFFER_TILE_SCREEN_WIDTH,
                FRAMEBUFFER_TILE_SCREEN_HEIGHT,
                0.0f,
                FRAMEBUFFER_TILE_NEAR_PLANE,
                FRAMEBUFFER_TILE_FAR_PLANE,
                FRAMEBUFFER_TILE_PROJECTION_SCALE);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  osVirtualToPhysical(transform),
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  osVirtualToPhysical(&g_sMenuIdentityMatrix),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                     FRAMEBUFFER_TILE_RENDER_MODE(1),
                     FRAMEBUFFER_TILE_RENDER_MODE(2));
    gDPSetCombineLERP(g_pGraphicsCommandWriteCursor++,
                      0,
                      0,
                      0,
                      TEXEL0,
                      0,
                      0,
                      0,
                      SHADE,
                      0,
                      0,
                      0,
                      TEXEL0,
                      0,
                      0,
                      0,
                      SHADE);
    gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_NONE);
    if (g_pFramebufferTileTransition->prepareFrame) {
        g_pFramebufferTileTransition->prepareFrame(g_nFramebufferTileTransitionProgress);
    }
    for (row = 0; row < FRAMEBUFFER_TILE_ROWS; row++) {
        for (column = 0; column < FRAMEBUFFER_TILE_COLUMNS; column++) {
            vertices = &g_aavFramebufferTransitionVertices[g_nViewportMatrixBank][vertexIndex];
            vertexIndex += FRAMEBUFFER_TILE_VERTICES;
            textureS = (column * FRAMEBUFFER_TILE_SCREEN_WIDTH << FRAMEBUFFER_TILE_TEXEL_SHIFT) /
                       FRAMEBUFFER_TILE_COLUMNS;
            textureT = (row * FRAMEBUFFER_TILE_SCREEN_HEIGHT << FRAMEBUFFER_TILE_TEXEL_SHIFT) /
                       FRAMEBUFFER_TILE_ROWS;
            left =
                ((textureS >> FRAMEBUFFER_TILE_TEXEL_SHIFT) - 1) & FRAMEBUFFER_TILE_LOAD_ALIGN_MASK;
            top = FRAMEBUFFER_TILE_MAX(0, (textureT >> FRAMEBUFFER_TILE_TEXEL_SHIFT) - 1);
            loadWidth =
                FRAMEBUFFER_TILE_MAX(0,
                                     FRAMEBUFFER_TILE_MIN(FRAMEBUFFER_TILE_SCREEN_WIDTH - 1 - left,
                                                          FRAMEBUFFER_TILE_LOAD_WIDTH_MAX));
            loadHeight =
                FRAMEBUFFER_TILE_MAX(0,
                                     FRAMEBUFFER_TILE_MIN(FRAMEBUFFER_TILE_SCREEN_HEIGHT - 1 - top,
                                                          FRAMEBUFFER_TILE_LOAD_HEIGHT_MAX));

            vertices[0].v.ob[0] = column * FRAMEBUFFER_TILE_WIDTH;
            vertices[0].v.ob[1] = row * FRAMEBUFFER_TILE_HEIGHT;
            vertices[0].v.ob[2] = 0;
            vertices[0].v.flag = 0;
            vertices[0].v.tc[0] = textureS - (left << FRAMEBUFFER_TILE_TEXEL_SHIFT);
            vertices[0].v.tc[1] = textureT - (top << FRAMEBUFFER_TILE_TEXEL_SHIFT);
            vertices[0].v.cn[0] = 0;
            vertices[0].v.cn[1] = 0;
            vertices[0].v.cn[2] = 0;
            vertices[0].v.cn[3] = 0;

            vertices[1].v.ob[0] = column * FRAMEBUFFER_TILE_WIDTH + FRAMEBUFFER_TILE_WIDTH;
            vertices[1].v.ob[1] = row * FRAMEBUFFER_TILE_HEIGHT;
            vertices[1].v.ob[2] = 0;
            vertices[1].v.flag = 0;
            vertices[1].v.tc[0] = textureS +
                                  (FRAMEBUFFER_TILE_WIDTH << FRAMEBUFFER_TILE_TEXEL_SHIFT) -
                                  (left << FRAMEBUFFER_TILE_TEXEL_SHIFT);
            vertices[1].v.tc[1] = textureT - (top << FRAMEBUFFER_TILE_TEXEL_SHIFT);
            vertices[1].v.cn[0] = 0;
            vertices[1].v.cn[1] = 0;
            vertices[1].v.cn[2] = 0;
            vertices[1].v.cn[3] = 0;

            vertices[2].v.ob[0] = column * FRAMEBUFFER_TILE_WIDTH + FRAMEBUFFER_TILE_WIDTH;
            vertices[2].v.ob[1] = row * FRAMEBUFFER_TILE_HEIGHT + FRAMEBUFFER_TILE_HEIGHT;
            vertices[2].v.ob[2] = 0;
            vertices[2].v.flag = 0;
            vertices[2].v.tc[0] = textureS +
                                  (FRAMEBUFFER_TILE_WIDTH << FRAMEBUFFER_TILE_TEXEL_SHIFT) -
                                  (left << FRAMEBUFFER_TILE_TEXEL_SHIFT);
            vertices[2].v.tc[1] = textureT +
                                  (FRAMEBUFFER_TILE_HEIGHT << FRAMEBUFFER_TILE_TEXEL_SHIFT) -
                                  (top << FRAMEBUFFER_TILE_TEXEL_SHIFT);
            vertices[2].v.cn[0] = 0;
            vertices[2].v.cn[1] = 0;
            vertices[2].v.cn[2] = 0;
            vertices[2].v.cn[3] = 0;

            vertices[3].v.ob[0] = column * FRAMEBUFFER_TILE_WIDTH;
            vertices[3].v.ob[1] = row * FRAMEBUFFER_TILE_HEIGHT + FRAMEBUFFER_TILE_HEIGHT;
            vertices[3].v.ob[2] = 0;
            vertices[3].v.flag = 0;
            vertices[3].v.tc[0] = textureS - (left << FRAMEBUFFER_TILE_TEXEL_SHIFT);
            vertices[3].v.tc[1] = textureT +
                                  (FRAMEBUFFER_TILE_HEIGHT << FRAMEBUFFER_TILE_TEXEL_SHIFT) -
                                  (top << FRAMEBUFFER_TILE_TEXEL_SHIFT);
            vertices[3].v.cn[0] = 0;
            vertices[3].v.cn[1] = 0;
            vertices[3].v.cn[2] = 0;
            vertices[3].v.cn[3] = 0;

            gDPSetTextureImage(g_pGraphicsCommandWriteCursor++,
                               G_IM_FMT_RGBA,
                               G_IM_SIZ_16b,
                               FRAMEBUFFER_TILE_SCREEN_WIDTH,
                               &g_pRaceDepthBuffer[top * FRAMEBUFFER_TILE_SCREEN_WIDTH + left]);
            gDPSetTile(g_pGraphicsCommandWriteCursor++,
                       G_IM_FMT_RGBA,
                       G_IM_SIZ_16b,
                       ((loadWidth + 1) * G_IM_SIZ_16b_BYTES + 7) >> 3,
                       0,
                       G_TX_LOADTILE,
                       0,
                       G_TX_CLAMP,
                       G_TX_NOMASK,
                       G_TX_NOLOD,
                       G_TX_CLAMP,
                       G_TX_NOMASK,
                       G_TX_NOLOD);
            gDPLoadSync(g_pGraphicsCommandWriteCursor++);
            gDPLoadTile(g_pGraphicsCommandWriteCursor++,
                        G_TX_LOADTILE,
                        0,
                        0,
                        loadWidth << G_TEXTURE_IMAGE_FRAC,
                        loadHeight << G_TEXTURE_IMAGE_FRAC);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetTile(g_pGraphicsCommandWriteCursor++,
                       G_IM_FMT_RGBA,
                       G_IM_SIZ_16b,
                       ((loadWidth + 1) * G_IM_SIZ_16b_BYTES + 7) >> 3,
                       0,
                       G_TX_RENDERTILE,
                       0,
                       G_TX_CLAMP,
                       G_TX_NOMASK,
                       G_TX_NOLOD,
                       G_TX_CLAMP,
                       G_TX_NOMASK,
                       G_TX_NOLOD);
            gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                           G_TX_RENDERTILE,
                           0,
                           0,
                           loadWidth << G_TEXTURE_IMAGE_FRAC,
                           loadHeight << G_TEXTURE_IMAGE_FRAC);
            if (g_pFramebufferTileTransition->renderTile) {
                g_pFramebufferTileTransition->renderTile(
                    g_nFramebufferTileTransitionProgress, column, row, vertices);
            } else {
                gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, FRAMEBUFFER_TILE_VERTICES, 0);
                gSP2Triangles(g_pGraphicsCommandWriteCursor++, 0, 2, 1, 0, 0, 3, 2, 0);
            }
        }
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if (g_pFramebufferTileTransition->finishFrame) {
        g_pFramebufferTileTransition->finishFrame(g_nFramebufferTileTransitionProgress);
    }
}
