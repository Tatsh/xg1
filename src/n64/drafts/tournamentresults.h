#ifndef XG1_TOURNAMENTRESULTS_DRAFT_H
#define XG1_TOURNAMENTRESULTS_DRAFT_H

#include "gamesavestate.h"
#include "menubackground.h"
#include "postraceresults.h"
#include "tournamentbracket.h"

enum {
    TOURNAMENT_HISTORY_TITLE = 0x5b,
    TOURNAMENT_HISTORY_WIN_TEXT = 0xa9,
    TOURNAMENT_HISTORY_LOSS_TEXT = 0xad,
    TOURNAMENT_HISTORY_NAME_TEXT = 0xb8,
    TOURNAMENT_HISTORY_ROUND_TEXT = 0xbc,
    TOURNAMENT_HISTORY_CHAMPION_TEXT = 0xc0
};

/** @ghidraAddress USA: 0x8017abe0 */
extern s32 g_nTournamentHistoryRoundCount;

/** @ghidraAddress USA: 0x8009e7a8 */
extern const char g_szTournamentHistoryAsciiFormat[];
/** @ghidraAddress USA: 0x8009e7ac */
extern const char g_szTournamentHistoryWideFormat[];
/** @ghidraAddress USA: 0x8009e7d0 */
extern const char g_szTournamentHistoryMissingOpponent[];
/** @ghidraAddress USA: 0x8009e8d4 */
extern const char g_szTournamentHistoryRoundFormat[];
/** @ghidraAddress USA: 0x8009e8d8 */
extern const char g_szTournamentHistoryTitleFormat[];

/** @ghidraAddress USA: 0x800f42e4 */
void RenderTournamentBracketBackgroundModel(void);

/** @ghidraAddress USA: 0x800f236c */
void ResolveTournamentMatchBranches(s32 entrantCount,
                                    s32 match,
                                    s32 *leftMatch,
                                    s32 *leftCount,
                                    s32 *leftEntrants,
                                    s32 *rightMatch,
                                    s32 *rightCount,
                                    s32 *rightEntrants,
                                    s32 *round);

/** @ghidraAddress USA: 0x800f253c */
void RemoveEliminatedTournamentEntrants(s32 *count, s32 *entrants, s32 match);

/**
 * @stub
 * @ghidraAddress USA: 0x800eeebc
 */
void RenderTournamentResultsScreen(void);

#endif
