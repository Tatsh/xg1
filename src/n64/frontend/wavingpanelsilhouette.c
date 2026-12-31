#include "n64/frontend/wavingpanelsilhouette.h"

#include "n64/graphics/raceviewport.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"

enum {
    WAVING_SILHOUETTE_LOW_ALPHA = 64,
    WAVING_SILHOUETTE_HIGH_ALPHA = 128,
    WAVING_SILHOUETTE_DEPTH = 0xffff
};

void DrawWavingPanelSilhouette(WavingArtworkPanel *panel, s32 highOpacity) {
    Vtx *vertices = GetResourceHandlePointer(panel->vertexAllocationHandle);
    s32 bufferIndex = g_nViewportMatrixBank;
    s32 row;
    s32 column;

    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(
        g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF | Z_CMP | ZMODE_XLU, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, WAVING_SILHOUETTE_DEPTH, 0);
    vertices += bufferIndex * WAVING_ARTWORK_VERTEX_ROWS * WAVING_ARTWORK_VERTEX_COLUMNS;
    if (highOpacity) {
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, WAVING_SILHOUETTE_HIGH_ALPHA);
    } else {
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, WAVING_SILHOUETTE_LOW_ALPHA);
    }
    for (row = 0; row < WAVING_ARTWORK_VERTEX_ROWS - 1; row++) {
        gSPVertex(g_pGraphicsCommandWriteCursor++,
                  vertices + row * WAVING_ARTWORK_VERTEX_COLUMNS,
                  WAVING_ARTWORK_VERTEX_COLUMNS * 2,
                  0);
        for (column = 0; column < WAVING_ARTWORK_VERTEX_COLUMNS - 1; column++) {
            gSP1Triangle(g_pGraphicsCommandWriteCursor++,
                         column,
                         column + WAVING_ARTWORK_VERTEX_COLUMNS + 1,
                         column + 1,
                         0);
            gSP1Triangle(g_pGraphicsCommandWriteCursor++,
                         column,
                         column + WAVING_ARTWORK_VERTEX_COLUMNS,
                         column + WAVING_ARTWORK_VERTEX_COLUMNS + 1,
                         0);
        }
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
}
