#include "n64/graphics/screenwaving.h"

#include "n64/frontend/wavingpanelmesh.h"
#include "n64/graphics/matrix.h"
#include "n64/graphics/raceviewport.h"
#include "n64/pickup/scorepickup.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/scene.h"

#define SCREEN_ARTWORK_X_SCALE 0.07f
#define SCREEN_ARTWORK_Y_SCALE 0.06f

enum {
    SCREEN_ARTWORK_MAX_CATCHUP_LAG = 4,
    SCREEN_ARTWORK_X_OFFSET = 4,
    SCREEN_ARTWORK_Y_OFFSET = 1,
    SCREEN_ARTWORK_WHITE = 255,
    SCREEN_ARTWORK_ALPHA = 128
};

void DrawScreenWavingArtwork(s32 x, s32 y) {
    f32 matrix[4][4];

    while (g_pSharedScorePickupArtwork->lastSimulationTick < g_nSimulationTick) {
        UpdateWavingPanelOscillators(g_pSharedScorePickupArtwork);
        g_pSharedScorePickupArtwork->lastSimulationTick =
            (s32)((u32)g_pSharedScorePickupArtwork->lastSimulationTick + 1);
        if (g_pSharedScorePickupArtwork->lastSimulationTick <
            (s32)((u32)g_nSimulationTick - SCREEN_ARTWORK_MAX_CATCHUP_LAG)) {
            g_pSharedScorePickupArtwork->lastSimulationTick = g_nSimulationTick;
        }
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_pAlternateDisplayListCursor);
    BuildScaleMatrix4x4(matrix, SCREEN_ARTWORK_X_SCALE, SCREEN_ARTWORK_Y_SCALE, 0.0f);
    CopyMatrixWithAddedTranslation(
        matrix, matrix, x + SCREEN_ARTWORK_X_OFFSET, y + SCREEN_ARTWORK_Y_OFFSET, 0.0f);
    PackFloatMatrixToRspFixed(matrix,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adScorePickupArtworkSetup);
    gDPSetTexturePersp(g_pAlternateDisplayListCursor++, G_TP_PERSP);
    gDPSetRenderMode(g_pAlternateDisplayListCursor++,
                     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1),
                     G_RM_AA_XLU_SURF2);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    SCREEN_ARTWORK_WHITE,
                    SCREEN_ARTWORK_WHITE,
                    SCREEN_ARTWORK_WHITE,
                    SCREEN_ARTWORK_ALPHA);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adMenuOrthographicProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    RenderWavingPanelMesh(g_pSharedScorePickupArtwork, SCREEN_ARTWORK_WHITE, 1, 1, 0);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
