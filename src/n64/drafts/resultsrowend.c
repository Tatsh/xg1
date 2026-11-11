#include "n64/drafts/postraceresults.h"
#include "n64/raceresults.h"

/** Double the signed slide magnitude before clamping its edge alpha. */
enum { RESULTS_ROW_EDGE_ALPHA_SCALE = 2 };

void EndAnimatedResultsRow(void) {
    s32 slide;
    s32 opacity;
    u32 leftColor;
    u32 rightColor;

    if (g_nResultsCellTextActive) {
        FinishResultsCellText();
    }
    slide = g_nResultsRowSlideOffsetX;
    if (slide != 0) {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        opacity = (slide < 0 ? -slide : slide) * RESULTS_ROW_EDGE_ALPHA_SCALE;
        opacity = RESULTS_CLAMP(opacity);
        if (slide < 0) {
            leftColor = RESULTS_BORDER_WHITE_RGB;
            rightColor = ((u32)opacity << RESULTS_BORDER_OPACITY_SHIFT) | RESULTS_BORDER_WHITE_RGB;
        } else {
            leftColor = ((u32)opacity << RESULTS_BORDER_OPACITY_SHIFT) | RESULTS_BORDER_WHITE_RGB;
            rightColor = RESULTS_BORDER_WHITE_RGB;
        }
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)(g_nPostRaceResultsX + g_nResultsRowSlideOffsetX),
                                (s16)g_nResultsCellY,
                                (s16)g_nPostRaceResultsWidth,
                                (s16)g_nPostRaceResultsRowHeight,
                                0,
                                0,
                                0,
                                leftColor,
                                rightColor,
                                rightColor,
                                leftColor);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    }
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuIdentityMatrix,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
}
