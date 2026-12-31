#include "n64/results/tournamentresults.h"

enum {
    RESULTS_PANEL_ROW_LIMIT = 8,
    RESULTS_PANEL_OFFSET_DIVISOR = 3,
    RESULTS_PANEL_ROW_SPAN = 27,
    TOURNAMENT_HISTORY_PANEL_LEFT = 20,
    TOURNAMENT_HISTORY_PANEL_TOP = 68,
    TOURNAMENT_HISTORY_PANEL_WIDTH = 280
};

/* Fewer rows move the panel down quadratically and make each row taller. */
static __inline__ void LayoutResultsPanel(s32 rows, s32 left, s32 top, s32 width) {
    g_nPostRaceResultsY = top + (RESULTS_PANEL_ROW_LIMIT - rows) *
                                    (RESULTS_PANEL_ROW_LIMIT - rows) / RESULTS_PANEL_OFFSET_DIVISOR;
    g_nPostRaceResultsX = left;
    g_nPostRaceResultsWidth = width;
    g_nPostRaceResultsHeight = (RESULTS_PANEL_ROW_SPAN - rows) * rows;
    g_nPostRaceResultsRowHeight = RESULTS_PANEL_ROW_SPAN - rows;
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT | G_CULL_BACK);
}

void RenderTournamentResultsScreen(void) {
    s32 leftEntrants[8];
    s32 rightEntrants[8];
    u16 name[20];
    s32 leftMatch;
    s32 leftCount;
    s32 rightMatch;
    s32 rightCount;
    s32 round;
    s32 match;
    s32 entrant;
    s32 opponent;
    s32 i;
    s32 row;
    u8 *source;
    u16 *text;

    DrawAnimatedMenuBackground(0, 0, 0, 255);
    RenderTournamentBracketBackgroundModel();
    LayoutResultsPanel(g_nTournamentHistoryRoundCount + 1,
                       TOURNAMENT_HISTORY_PANEL_LEFT,
                       TOURNAMENT_HISTORY_PANEL_TOP,
                       TOURNAMENT_HISTORY_PANEL_WIDTH);
    if (BeginAnimatedResultsRow(0, -1, -1, 0, 0xffffff)) {
        if (DrawAnimatedResultsCell(
                -1,
                g_wResultsResourceHandle,
                g_sLiveGameSave.customRacers[g_adPostRaceResultRowStyles[0]].identity.vehicleIndex,
                32,
                32,
                0,
                0)) {
            source =
                (u8 *)g_sLiveGameSave.customRacers[g_adPostRaceResultRowStyles[0]].identity.name;
            for (i = 0; source[i]; i++) {
                name[i] = source[i];
            }
            name[i] = 0;
            if (g_sLiveGameSave.customRacers[g_adPostRaceResultRowStyles[0]].identity.points >
                g_sLiveGameSave.tournamentStageIndex) {
                text = SubstituteOneWideStringArgument(
                    ResolveLocalizedMenuText(TOURNAMENT_HISTORY_CHAMPION_TEXT), name);
            } else {
                text = SubstituteOneWideStringArgument(
                    ResolveLocalizedMenuText(TOURNAMENT_HISTORY_NAME_TEXT), name);
            }
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor, g_szTournamentHistoryWideFormat, text);
        }
        EndAnimatedResultsRow();
    }
    for (row = 0; row < g_nTournamentHistoryRoundCount; row++) {
        if (!BeginAnimatedResultsRow(row + 1, 1, 1, 1, 0xffffff)) {
            continue;
        }
        if (DrawAnimatedResultsCell(64, 0, 0, 0, 0, 0, 0)) {
            FormatWideSignedInteger(name, row + 1);
            text = SubstituteOneWideStringArgument(
                ResolveLocalizedMenuText(TOURNAMENT_HISTORY_ROUND_TEXT), name);
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor, g_szTournamentHistoryRoundFormat, 0xc0c0c0, text);
        }
        entrant = g_adPostRaceResultRowStyles[row + 1];
        match = g_sLiveGameSave.tournamentEntrantCount - 2;
        ResolveTournamentMatchBranches(g_sLiveGameSave.tournamentEntrantCount,
                                       match,
                                       &leftMatch,
                                       &leftCount,
                                       leftEntrants,
                                       &rightMatch,
                                       &rightCount,
                                       rightEntrants,
                                       &round);
        while ((row < round) & (match >= 0)) {
            match = rightMatch;
            for (i = 0; i < leftCount; i++) {
                if (leftEntrants[i] == entrant) {
                    match = leftMatch;
                    break;
                }
            }
            ResolveTournamentMatchBranches(g_sLiveGameSave.tournamentEntrantCount,
                                           match,
                                           &leftMatch,
                                           &leftCount,
                                           leftEntrants,
                                           &rightMatch,
                                           &rightCount,
                                           rightEntrants,
                                           &round);
        }
        if (match >= 0) {
            RemoveEliminatedTournamentEntrants(&leftCount, leftEntrants, match);
            RemoveEliminatedTournamentEntrants(&rightCount, rightEntrants, match);
        }
        if (match >= 0 && (leftEntrants[0] == entrant || rightEntrants[0] == entrant)) {
            opponent = leftEntrants[0] == entrant ? rightEntrants[0] : leftEntrants[0];
            source = (u8 *)g_sLiveGameSave.customRacers[opponent].identity.name;
            for (i = 0; source[i]; i++) {
                name[i] = source[i];
            }
            name[i] = 0;
            if (g_sLiveGameSave.customRacers[entrant].identity.points >
                g_sLiveGameSave.customRacers[opponent].identity.points) {
                text = SubstituteOneWideStringArgument(
                    ResolveLocalizedMenuText(
                        TOURNAMENT_HISTORY_WIN_TEXT +
                        g_sLiveGameSave.customRacers[opponent].identity.resultRating),
                    name);
            } else {
                text = SubstituteOneWideStringArgument(
                    ResolveLocalizedMenuText(
                        TOURNAMENT_HISTORY_LOSS_TEXT +
                        g_sLiveGameSave.customRacers[entrant].identity.resultRating),
                    name);
            }
            if (DrawAnimatedResultsCell(
                    -1,
                    g_wResultsResourceHandle,
                    g_sLiveGameSave.customRacers[opponent].identity.vehicleIndex,
                    -24,
                    -24,
                    0,
                    0)) {
                RenderFormattedStyledText(
                    &g_pGraphicsCommandWriteCursor, g_szTournamentHistoryWideFormat, text);
            }
        } else if (DrawAnimatedResultsCell(-1, 0, 0, 0, 0, 0, 0)) {
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szTournamentHistoryAsciiFormat,
                                      g_szTournamentHistoryMissingOpponent);
        }
        EndAnimatedResultsRow();
    }
    DrawResultsPanelBorder();
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szTournamentHistoryTitleFormat,
                              0,
                              32,
                              320,
                              1,
                              0,
                              16,
                              0xffffff,
                              ResolveLocalizedMenuText(TOURNAMENT_HISTORY_TITLE));
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            40,
                            320,
                            2,
                            0,
                            0,
                            0,
                            0x20404040,
                            0xffffffff,
                            0xffffffff,
                            0x20404040);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            220,
                            320,
                            2,
                            0,
                            0,
                            0,
                            0xffffffff,
                            0x20404040,
                            0x20404040,
                            0xffffffff);
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
}
