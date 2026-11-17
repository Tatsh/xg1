#include "n64/drafts/bracketmatch.h"

void DrawTournamentBracketMatchBox(s32 x,
                                   s32 y,
                                   s32 match,
                                   s32 depth,
                                   s32 leftMatch,
                                   s32 leftCount,
                                   s32 *leftEntrants,
                                   s32 rightMatch,
                                   s32 rightCount,
                                   s32 *rightEntrants) {
    s32 height;
    s32 borderHeight;
    s32 borderWidth;
    s32 top;
    s32 textAlpha;
    s32 fillAlpha;
    u32 leftColor;
    u32 rightColor;
    u32 lightBorder;
    u32 darkBorder;

    height = depth * BRACKET_MATCH_DEPTH_HEIGHT + BRACKET_MATCH_HEIGHT;
    borderWidth = BRACKET_MATCH_WIDTH;
    borderHeight = height;
    top = y - depth * BRACKET_MATCH_DEPTH_Y;
    if (match < g_sLiveGameSave.tournamentStageIndex) {
        leftColor = BRACKET_MATCH_ELIMINATED_COLOR |
                    -(match < g_sLiveGameSave.customRacers[*leftEntrants].identity.points);
        rightColor = BRACKET_MATCH_ELIMINATED_COLOR |
                     -(match < g_sLiveGameSave.customRacers[*rightEntrants].identity.points);
        textAlpha = BRACKET_MATCH_TEXT_ALPHA;
        fillAlpha = BRACKET_MATCH_NORMAL_FILL_ALPHA;
        lightBorder = BRACKET_MATCH_LIGHT_BORDER;
        darkBorder = BRACKET_MATCH_DARK_BORDER;
    } else if (match == g_sLiveGameSave.tournamentStageIndex) {
        textAlpha =
            (f64)sinf((f32)((f64)(f32)g_nMenuWorkerFrameCounter * g_dBracketMatchPulseRate)) *
                g_dBracketMatchPulseAmplitude +
            g_dBracketMatchPulseBias;
        leftColor = BRACKET_MATCH_CURRENT_TEXT_COLOR;
        rightColor = BRACKET_MATCH_CURRENT_TEXT_COLOR;
        borderWidth = BRACKET_MATCH_WIDTH + BRACKET_MATCH_BORDER_WIDTH;
        borderHeight = height + BRACKET_MATCH_BORDER_WIDTH;
        fillAlpha = BRACKET_MATCH_CURRENT_FILL_ALPHA;
        lightBorder =
            ((BRACKET_MATCH_TEXT_ALPHA - textAlpha) << 16) | BRACKET_MATCH_PULSE_BORDER_BASE;
        darkBorder = lightBorder;
    } else {
        rightColor = BRACKET_MATCH_FUTURE_TEXT_COLOR;
        leftColor = BRACKET_MATCH_FUTURE_TEXT_COLOR;
        textAlpha = BRACKET_MATCH_TEXT_ALPHA;
        fillAlpha = BRACKET_MATCH_NORMAL_FILL_ALPHA;
        lightBorder = BRACKET_MATCH_LIGHT_BORDER;
        darkBorder = BRACKET_MATCH_DARK_BORDER;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    if (fillAlpha) {
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)x,
                                (s16)top,
                                BRACKET_MATCH_WIDTH,
                                (s16)height,
                                0,
                                0,
                                0,
                                (fillAlpha << 24) | BRACKET_MATCH_FILL_LIGHT_RGB,
                                (fillAlpha << 24) | BRACKET_MATCH_FILL_MIDDLE_RGB,
                                fillAlpha << 24,
                                (fillAlpha << 24) | BRACKET_MATCH_FILL_DARK_RGB);
    }
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            (s16)(x - BRACKET_MATCH_BORDER_WIDTH),
                            (s16)(top - BRACKET_MATCH_BORDER_WIDTH),
                            BRACKET_MATCH_BORDER_WIDTH,
                            (s16)(borderHeight + BRACKET_MATCH_BORDER_WIDTH),
                            0,
                            0,
                            0,
                            lightBorder,
                            lightBorder,
                            lightBorder,
                            lightBorder);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            (s16)x,
                            (s16)(top - BRACKET_MATCH_BORDER_WIDTH),
                            borderWidth,
                            BRACKET_MATCH_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            lightBorder,
                            lightBorder,
                            lightBorder,
                            lightBorder);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            (s16)(x + BRACKET_MATCH_WIDTH),
                            (s16)top,
                            BRACKET_MATCH_BORDER_WIDTH,
                            (s16)height,
                            0,
                            0,
                            0,
                            darkBorder,
                            darkBorder,
                            darkBorder,
                            darkBorder);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            (s16)x,
                            (s16)(top + height),
                            BRACKET_MATCH_WIDTH + BRACKET_MATCH_BORDER_WIDTH,
                            BRACKET_MATCH_BORDER_WIDTH,
                            0,
                            0,
                            0,
                            darkBorder,
                            darkBorder,
                            darkBorder,
                            darkBorder);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szBracketMatchTextFormat,
                              FONT_ALIGN_CENTER,
                              BRACKET_MATCH_FONT_HEIGHT,
                              leftColor,
                              textAlpha,
                              x,
                              top + height * BRACKET_MATCH_TEXT_Y_NUMERATOR /
                                        BRACKET_MATCH_TEXT_Y_DENOMINATOR,
                              BRACKET_MATCH_WIDTH,
                              height,
                              leftCount == BRACKET_MATCH_SINGLE_ENTRANT ?
                                  g_sLiveGameSave.customRacers[*leftEntrants].identity.name :
                                  g_szBracketMatchUndecidedEntrant,
                              rightColor,
                              rightCount == BRACKET_MATCH_SINGLE_ENTRANT ?
                                  g_sLiveGameSave.customRacers[*rightEntrants].identity.name :
                                  g_szBracketMatchUndecidedEntrant);
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
}
