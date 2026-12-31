#include "n64/frontend/wavingpanelmesh.h"

#include "n64/graphics/raceviewport.h"
#include "n64/runtime/graphicsmemory.h"

enum {
    WAVING_PANEL_WIDTH = 320,
    WAVING_PANEL_ROW_HEIGHT = 60,
    WAVING_PANEL_HISTORY_STRIDE = 9,
    WAVING_PANEL_TEXTURE_COORDINATE_FRACTION_BITS = 5,
    WAVING_PANEL_WHITE = 255
};

#define WAVING_PANEL_MIN(a, b) ((a) < (b) ? (a) : (b))
#define WAVING_PANEL_MAX(a, b) ((a) <= (b) ? (b) : (a))
#define WAVING_PANEL_TEXTURE_COMBINE TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0
#define WAVING_PANEL_OPAQUE_MODE                                                                   \
    (AA_EN | IM_RD | ALPHA_CVG_SEL | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM) |    \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))

void RenderWavingPanelMesh(
    WavingArtworkPanel *panel, s32 opacity, s32 depthTest, s32 alternate, s32 decal) {
    Vtx *vertices;
    Vtx *vertex;
    s32 row;
    s32 column;
    s32 intensity;
    s32 baseX;
    f32 y;
    f32 horizontalOffset;
    f32 displacement;

    vertices = &panel->vertices[g_nViewportMatrixBank][0][0];
    for (row = 0; row < WAVING_ARTWORK_VERTEX_ROWS; row++) {
        for (column = 0; column < WAVING_ARTWORK_VERTEX_COLUMNS; column++) {
            displacement = panel->displacementHistory[column * WAVING_PANEL_HISTORY_STRIDE][row];
            displacement = displacement * (f32)column * panel->displacementScale * 0.125f;
            intensity = WAVING_PANEL_MAX(
                WAVING_PANEL_MIN((s32)(192.0f - displacement * 128.0f), WAVING_PANEL_WHITE), 0);
            horizontalOffset = displacement + displacement;
            vertex = &vertices[column + row * WAVING_ARTWORK_VERTEX_COLUMNS];
            baseX = column * WAVING_PANEL_WIDTH / (WAVING_ARTWORK_VERTEX_COLUMNS - 1);
            y = (f32)(row * WAVING_PANEL_ROW_HEIGHT) + displacement * 8.0f;
            vertex->v.ob[2] = displacement * 32.0f;
            vertex->v.ob[1] = y;
            vertex->v.ob[0] = (f32)baseX + horizontalOffset;
            vertex->v.tc[0] = ((column * (panel->textureWidth - 1))
                               << WAVING_PANEL_TEXTURE_COORDINATE_FRACTION_BITS) /
                              (WAVING_ARTWORK_VERTEX_COLUMNS - 1);
            vertex->v.tc[1] = ((row * (panel->textureHeight - 1))
                               << WAVING_PANEL_TEXTURE_COORDINATE_FRACTION_BITS) /
                              (WAVING_ARTWORK_VERTEX_ROWS - 1);
            vertex->v.cn[3] = WAVING_PANEL_WHITE;
            vertex->v.cn[0] = intensity;
            vertex->v.cn[1] = intensity;
            vertex->v.cn[2] = intensity;
        }
    }
    if (alternate) {
        for (row = 0; row < WAVING_ARTWORK_VERTEX_ROWS - 1; row++) {
            gSPVertex(g_pAlternateDisplayListCursor++,
                      &vertices[row * WAVING_ARTWORK_VERTEX_COLUMNS],
                      WAVING_ARTWORK_VERTEX_COLUMNS * 2,
                      0);
            for (column = 0; column < WAVING_ARTWORK_VERTEX_COLUMNS - 1; column++) {
                gSP2Triangles(g_pAlternateDisplayListCursor++,
                              column,
                              column + WAVING_ARTWORK_VERTEX_COLUMNS + 1,
                              column + 1,
                              0,
                              column,
                              column + WAVING_ARTWORK_VERTEX_COLUMNS,
                              column + WAVING_ARTWORK_VERTEX_COLUMNS + 1,
                              0);
            }
        }
    } else {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (depthTest) {
            if (opacity < WAVING_PANEL_WHITE) {
                if (decal) {
                    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                                     G_RM_AA_XLU_SURF | Z_CMP | ZMODE_DEC,
                                     G_RM_AA_XLU_SURF2);
                } else {
                    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                                     G_RM_AA_XLU_SURF | Z_CMP | Z_UPD,
                                     G_RM_AA_XLU_SURF2);
                }
            } else {
                gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                                 WAVING_PANEL_OPAQUE_MODE | Z_CMP | Z_UPD,
                                 G_RM_NOOP2);
            }
        } else {
            if (opacity < WAVING_PANEL_WHITE) {
                gDPSetRenderMode(
                    g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
            } else {
                gDPSetRenderMode(
                    g_pGraphicsCommandWriteCursor++, WAVING_PANEL_OPAQUE_MODE, G_RM_NOOP2);
            }
        }
        if (panel->texturePixels) {
            gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                              WAVING_PANEL_TEXTURE_COMBINE,
                              WAVING_PANEL_TEXTURE_COMBINE);
            gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
            gDPLoadTextureBlock(g_pGraphicsCommandWriteCursor++,
                                panel->texturePixels,
                                G_IM_FMT_I,
                                G_IM_SIZ_8b,
                                panel->textureWidth,
                                panel->textureHeight,
                                0,
                                G_TX_CLAMP,
                                G_TX_CLAMP,
                                G_TX_NOMASK,
                                G_TX_NOMASK,
                                G_TX_NOLOD,
                                G_TX_NOLOD);
            gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++, panel->texturePalette);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            WAVING_PANEL_WHITE,
                            WAVING_PANEL_WHITE,
                            WAVING_PANEL_WHITE,
                            opacity);
        } else {
            gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        }
        for (row = 0; row < WAVING_ARTWORK_VERTEX_ROWS - 1; row++) {
            gSPVertex(g_pGraphicsCommandWriteCursor++,
                      &vertices[row * WAVING_ARTWORK_VERTEX_COLUMNS],
                      WAVING_ARTWORK_VERTEX_COLUMNS * 2,
                      0);
            for (column = 0; column < WAVING_ARTWORK_VERTEX_COLUMNS - 1; column++) {
                gSP2Triangles(g_pGraphicsCommandWriteCursor++,
                              column,
                              column + WAVING_ARTWORK_VERTEX_COLUMNS + 1,
                              column + 1,
                              0,
                              column,
                              column + WAVING_ARTWORK_VERTEX_COLUMNS,
                              column + WAVING_ARTWORK_VERTEX_COLUMNS + 1,
                              0);
            }
        }
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    }
}
