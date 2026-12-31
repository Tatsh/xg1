#include "n64/results/resultsborder.h"

void DrawResultsPanelBorder(void) {
    s32 opacity = (s32)((u32)g_nPostRaceResultsTick * RESULTS_BORDER_FADE_NUMERATOR) /
                  RESULTS_BORDER_FADE_DENOMINATOR;
    u32 white, black;

    if (opacity > RESULTS_BORDER_OPAQUE) {
        opacity = RESULTS_BORDER_OPAQUE;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK);
    black = (u32)opacity << RESULTS_BORDER_OPACITY_SHIFT;
    white = black | RESULTS_BORDER_WHITE_RGB;
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            (s16)(g_nPostRaceResultsX - RESULTS_BORDER_THICKNESS),
                            (s16)(g_nPostRaceResultsY - RESULTS_BORDER_THICKNESS),
                            RESULTS_BORDER_THICKNESS,
                            (s16)(g_nPostRaceResultsHeight + RESULTS_BORDER_THICKNESS),
                            0,
                            0,
                            0,
                            white,
                            white,
                            white,
                            white);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            (s16)g_nPostRaceResultsX,
                            (s16)(g_nPostRaceResultsY - RESULTS_BORDER_THICKNESS),
                            (s16)g_nPostRaceResultsWidth,
                            RESULTS_BORDER_THICKNESS,
                            0,
                            0,
                            0,
                            white,
                            white,
                            white,
                            white);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            (s16)((u32)g_nPostRaceResultsX + (u32)g_nPostRaceResultsWidth),
                            (s16)g_nPostRaceResultsY,
                            RESULTS_BORDER_THICKNESS,
                            (s16)g_nPostRaceResultsHeight,
                            0,
                            0,
                            0,
                            black,
                            black,
                            black,
                            black);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            (s16)g_nPostRaceResultsX,
                            (s16)((u32)g_nPostRaceResultsY + (u32)g_nPostRaceResultsHeight),
                            (s16)(g_nPostRaceResultsWidth + RESULTS_BORDER_THICKNESS),
                            RESULTS_BORDER_THICKNESS,
                            0,
                            0,
                            0,
                            black,
                            black,
                            black,
                            black);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
}
