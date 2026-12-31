#include "n64/results/fadingracestatus.h"

void DrawFadingRaceStatusPanel(s32 x, s32 y, s32 inRace, s32 allowRestart) {
    s32 firstColor;
    s32 secondColor;
    s32 thirdColor;
    if (allowRestart) {
        y -= PAUSE_PANEL_EXPANDED_OFFSET;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_NONE);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_DISABLE);
    if (inRace) {
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        PAUSE_PANEL_BACKGROUND_GRAY,
                        PAUSE_PANEL_BACKGROUND_GRAY,
                        PAUSE_PANEL_BACKGROUND_GRAY,
                        g_nPauseTransitionOpacity * 2 / 3);
    } else {
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        PAUSE_PANEL_BACKGROUND_GRAY,
                        PAUSE_PANEL_BACKGROUND_GRAY,
                        PAUSE_PANEL_BACKGROUND_GRAY,
                        g_nPauseTransitionOpacity * 15 / 16);
    }
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP : PAUSE_PANEL_TOP,
                     PAUSE_PANEL_RIGHT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM : PAUSE_PANEL_BOTTOM);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, g_nPauseTransitionOpacity / 2);
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_DIVIDER : PAUSE_PANEL_DIVIDER,
                     PAUSE_PANEL_RIGHT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_DIVIDER + 1 : PAUSE_PANEL_DIVIDER + 1);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    PAUSE_PANEL_WHITE,
                    PAUSE_PANEL_WHITE,
                    PAUSE_PANEL_WHITE,
                    g_nPauseTransitionOpacity / 2);
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_DIVIDER + 1 : PAUSE_PANEL_DIVIDER + 1,
                     PAUSE_PANEL_RIGHT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_DIVIDER + 2 : PAUSE_PANEL_DIVIDER + 2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    PAUSE_PANEL_WHITE,
                    PAUSE_PANEL_WHITE,
                    PAUSE_PANEL_WHITE,
                    g_nPauseTransitionOpacity * 3 / 4);
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT - 1,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP - 1 : PAUSE_PANEL_TOP - 1,
                     PAUSE_PANEL_RIGHT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP : PAUSE_PANEL_TOP);
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT - 1,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP : PAUSE_PANEL_TOP,
                     PAUSE_PANEL_LEFT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM : PAUSE_PANEL_BOTTOM);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, (u8)g_nPauseTransitionOpacity);
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM : PAUSE_PANEL_BOTTOM,
                     PAUSE_PANEL_RIGHT + 1,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM + 1 : PAUSE_PANEL_BOTTOM + 1);
    PAUSE_PANEL_RECT(PAUSE_PANEL_RIGHT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP : PAUSE_PANEL_TOP,
                     PAUSE_PANEL_RIGHT + 1,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM + 1 : PAUSE_PANEL_BOTTOM + 1);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, 0);
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT - 2,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP - 2 : PAUSE_PANEL_TOP - 2,
                     PAUSE_PANEL_RIGHT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP : PAUSE_PANEL_TOP);
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT - 2,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP : PAUSE_PANEL_TOP,
                     PAUSE_PANEL_LEFT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM : PAUSE_PANEL_BOTTOM);
    PAUSE_PANEL_RECT(PAUSE_PANEL_LEFT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM : PAUSE_PANEL_BOTTOM,
                     PAUSE_PANEL_RIGHT + 2,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM + 2 : PAUSE_PANEL_BOTTOM + 2);
    PAUSE_PANEL_RECT(PAUSE_PANEL_RIGHT,
                     allowRestart ? PAUSE_PANEL_EXPANDED_TOP : PAUSE_PANEL_TOP,
                     PAUSE_PANEL_RIGHT + 2,
                     allowRestart ? PAUSE_PANEL_EXPANDED_BOTTOM + 2 : PAUSE_PANEL_BOTTOM + 2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_MAGICSQ);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    SetFontBatchingEnabled(0);
    firstColor = PAUSE_PANEL_CLAMP(PAUSE_PANEL_MAX_ALPHA - g_nPauseMenuSelectionSmoothed);
    firstColor = PAUSE_PANEL_COLOR(firstColor);
    secondColor = PAUSE_PANEL_CLAMP(PAUSE_PANEL_TRIANGLE(g_nPauseMenuSelectionSmoothed));
    secondColor = PAUSE_PANEL_COLOR(secondColor);
    thirdColor = PAUSE_PANEL_CLAMP(g_nPauseMenuSelectionSmoothed - PAUSE_PANEL_MAX_ALPHA);
    thirdColor = PAUSE_PANEL_COLOR(thirdColor);
    if (g_nPauseConfirmationSelectionSmoothed < PAUSE_PANEL_MAX_ALPHA) {
        if (allowRestart) {
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szPauseFourRowFormat,
                FONT_ALIGN_CENTER,
                PAUSE_PANEL_FONT_SCALE,
                PAUSE_PANEL_TEXT_SHADOW,
                g_nPauseTransitionOpacity *
                    (PAUSE_PANEL_MAX_ALPHA - g_nPauseConfirmationSelectionSmoothed) /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_TITLE_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseHeading,
                firstColor,
                g_nPauseTransitionOpacity *
                    (PAUSE_PANEL_MAX_ALPHA - g_nPauseConfirmationSelectionSmoothed) /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_FIRST_ROW_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseResumeLabel,
                secondColor,
                g_nPauseTransitionOpacity *
                    (PAUSE_PANEL_MAX_ALPHA - g_nPauseConfirmationSelectionSmoothed) /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_SECOND_ROW_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseRestartLabel,
                thirdColor,
                g_nPauseTransitionOpacity *
                    (PAUSE_PANEL_MAX_ALPHA - g_nPauseConfirmationSelectionSmoothed) /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_THIRD_ROW_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseQuitLabel);
        } else {
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szPauseThreeRowFormat,
                FONT_ALIGN_CENTER,
                PAUSE_PANEL_FONT_SCALE,
                PAUSE_PANEL_TEXT_SHADOW,
                g_nPauseTransitionOpacity *
                    (PAUSE_PANEL_MAX_ALPHA - g_nPauseConfirmationSelectionSmoothed) /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_TITLE_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseHeading,
                firstColor,
                g_nPauseTransitionOpacity *
                    (PAUSE_PANEL_MAX_ALPHA - g_nPauseConfirmationSelectionSmoothed) /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_FIRST_ROW_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseResumeLabel,
                secondColor,
                g_nPauseTransitionOpacity *
                    (PAUSE_PANEL_MAX_ALPHA - g_nPauseConfirmationSelectionSmoothed) /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_SECOND_ROW_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseQuitLabel);
        }
    }
    if (g_nPauseConfirmationSelectionSmoothed > 0) {
        if (allowRestart) {
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szPauseThreeRowFormat,
                FONT_ALIGN_CENTER,
                PAUSE_PANEL_FONT_SCALE,
                PAUSE_PANEL_TEXT_SHADOW,
                g_nPauseTransitionOpacity * g_nPauseConfirmationSelectionSmoothed /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_TITLE_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_nPauseRestartRequested ? g_awPauseRestartQuestion : g_awPauseQuitQuestion,
                firstColor,
                g_nPauseTransitionOpacity * g_nPauseConfirmationSelectionSmoothed /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_CONFIRM_FIRST_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseYesLabel,
                secondColor,
                g_nPauseTransitionOpacity * g_nPauseConfirmationSelectionSmoothed /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_CONFIRM_SECOND_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseNoLabel);
        } else {
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szPauseThreeRowFormat,
                FONT_ALIGN_CENTER,
                PAUSE_PANEL_FONT_SCALE,
                PAUSE_PANEL_TEXT_SHADOW,
                g_nPauseTransitionOpacity * g_nPauseConfirmationSelectionSmoothed /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_TITLE_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseQuitQuestion,
                firstColor,
                g_nPauseTransitionOpacity * g_nPauseConfirmationSelectionSmoothed /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_FIRST_ROW_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseYesLabel,
                secondColor,
                g_nPauseTransitionOpacity * g_nPauseConfirmationSelectionSmoothed /
                    PAUSE_PANEL_MAX_ALPHA,
                x - PAUSE_PANEL_TEXT_X_OFFSET,
                y + PAUSE_PANEL_SECOND_ROW_OFFSET,
                PAUSE_PANEL_TEXT_REGION_WIDTH,
                PAUSE_PANEL_TEXT_REGION_HEIGHT,
                g_awPauseNoLabel);
        }
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
}
