#include "tournamentresults.h"

void RenderTournamentResultsScreen(void) {
    s32 leftEntrants[8];
    s32 rightEntrants[8];
    u16 name[20];
    s32 leftMatch;
    s32 leftCount;
    s32 rightMatch;
    s32 rightCount;
    s32 round;
    s32 row;
    s32 match;
    s32 entrant;
    s32 opponent;
    s32 i;
    s32 rows;
    s32 rowHeight;
    u8 *source;
    u16 *text;

    DrawAnimatedMenuBackground(0, 0, 0, 255);
    RenderTournamentBracketBackgroundModel();
    rows = g_nTournamentHistoryRoundCount + 1;
    g_nPostRaceResultsX = 20;
    g_nPostRaceResultsY = 68 + (8 - rows) * (8 - rows) / 3;
    g_nPostRaceResultsWidth = 280;
    rowHeight = 27 - rows;
    g_nPostRaceResultsHeight = rowHeight * rows;
    g_nPostRaceResultsRowHeight = rowHeight;
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT | G_CULL_BACK);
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
            for (i = 0; *source; i++) {
                name[i] = *source++;
            }
            name[i] = 0;
            i = TOURNAMENT_HISTORY_NAME_TEXT;
            if (g_sLiveGameSave.tournamentStageIndex <
                g_sLiveGameSave.customRacers[g_adPostRaceResultRowStyles[0]].identity.points) {
                i = TOURNAMENT_HISTORY_CHAMPION_TEXT;
            }
            text = SubstituteOneWideStringArgument(ResolveLocalizedMenuText(i), name);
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
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szTournamentHistoryRoundFormat,
                0xc0c0c0,
                SubstituteOneWideStringArgument(
                    ResolveLocalizedMenuText(TOURNAMENT_HISTORY_ROUND_TEXT), name));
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
            for (i = 0; *source; i++) {
                name[i] = *source++;
            }
            name[i] = 0;
            if (g_sLiveGameSave.customRacers[opponent].identity.points <
                g_sLiveGameSave.customRacers[entrant].identity.points) {
                i = TOURNAMENT_HISTORY_WIN_TEXT +
                    g_sLiveGameSave.customRacers[opponent].identity.resultRating;
            } else {
                i = TOURNAMENT_HISTORY_LOSS_TEXT +
                    g_sLiveGameSave.customRacers[entrant].identity.resultRating;
            }
            text = SubstituteOneWideStringArgument(ResolveLocalizedMenuText(i), name);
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
