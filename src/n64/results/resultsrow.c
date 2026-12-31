#include "n64/results/resultsrow.h"

#include "n64/libultra/include/gu.h"
#include "n64/results/resultscascade.h"

enum {
    RESULTS_ROW_DELAY = 6,
    RESULTS_ROW_OPACITY_STEP = 16,
    RESULTS_ROW_MAX_OPACITY = 255,
    RESULTS_ROW_SLIDE_DISTANCE = 320,
    RESULTS_ROW_SLIDE_STEP = 12,
    RESULTS_ROW_SLIDE_DIVISOR = 65536
};

s32 BeginAnimatedResultsRow(
    s32 row, s32 firstColumn, s32 lastColumn, s32 flipStartColumn, u32 color) {
    Mtx toOrigin;
    Mtx rotation;
    Mtx fromOrigin;
    s32 reveal = (s32)((u32)g_nPostRaceResultsTick - (u32)row * RESULTS_ROW_DELAY);
    s32 opacity;
    s32 slide;

    g_nResultsRowRevealTick = reveal;
    if (reveal <= 0) {
        return 0;
    }
    opacity = (s32)((u32)reveal * RESULTS_ROW_OPACITY_STEP);
    g_nResultsRowIndex = row;
    g_nResultsFirstRevealColumn = firstColumn;
    g_nResultsLastRevealColumn = lastColumn;
    g_nResultsFlipStartColumn = flipStartColumn;
    g_dwResultsRowTextColor = color;
    g_nResultsCellIndex = 0;
    g_nResultsCellX = g_nPostRaceResultsX;
    g_nResultsCellY = (s32)((u32)g_nPostRaceResultsY + (u32)row * g_nPostRaceResultsRowHeight);
    if (opacity > RESULTS_ROW_MAX_OPACITY) {
        opacity = RESULTS_ROW_MAX_OPACITY;
    }
    slide = (s32)((u32)RESULTS_ROW_SLIDE_DISTANCE - (u32)reveal * RESULTS_ROW_SLIDE_STEP);
    slide = slide < 0 ? 0 : slide;
    g_nResultsRowOpacity = opacity;
    g_nResultsRowSlideOffsetX = slide;
    g_nResultsRowSlideOffsetX = (s32)((u32)slide * slide * slide) / RESULTS_ROW_SLIDE_DIVISOR;
    if (row & 1) {
        g_nResultsRowSlideOffsetX = (s32)(0U - (u32)g_nResultsRowSlideOffsetX);
    }
    g_nResultsRowFlipAngle = g_anPostRaceRowFlipAngles[row];
    if (g_nResultsRowFlipAngle) {
        g_pResultsRowFlipMatrix =
            &g_pMenuGraphicsFrame->matrices[g_pMenuGraphicsFrame->matrixCount++];
        guTranslate(
            &toOrigin,
            0.0f,
            (f32)(s32)(0U - ((u32)g_nResultsCellY + (u32)(g_nPostRaceResultsRowHeight / 2))),
            0.0f);
        guRotateRPY((u32 *)&rotation, (f32)g_nResultsRowFlipAngle, 0.0f, 0.0f);
        guTranslate(&fromOrigin,
                    0.0f,
                    (f32)(s32)((u32)g_nResultsCellY + (u32)(g_nPostRaceResultsRowHeight / 2)),
                    0.0f);
        guMtxCatL((u32 *)&toOrigin, (u32 *)&rotation, (u32 *)g_pResultsRowFlipMatrix);
        guMtxCatL(
            (u32 *)g_pResultsRowFlipMatrix, (u32 *)&fromOrigin, (u32 *)g_pResultsRowFlipMatrix);
    }
    return 1;
}
