#ifndef XG1_TOURNAMENTBRACKET_H
#define XG1_TOURNAMENTBRACKET_H

#include "lzss.h"
#include "menu.h"
#include "menuentry.h"

/** @ghidraAddress USA: 0x8010d378 */
extern MenuScreenDescriptor g_sTournamentRosterScreen;

#define TOURNAMENT_MAX_ENTRANTS 16

enum { TOURNAMENT_MATCH_NONE = -1 };

/** @ghidraAddress USA: 0x800f22a0 */
void CollectTournamentBracketLeafEntrants(
    s32 entrantCount, s32 node, s32 *count, s32 *entrants, s32 *match);

enum {
    TOURNAMENT_ROSTER_ENTRY_ADD_PLAYER = 0,
    TOURNAMENT_ROSTER_ENTRY_DELETE_PLAYER = 1,
    TOURNAMENT_ROSTER_ENTRY_RENAME_PLAYER = 2,
    TOURNAMENT_ROSTER_ENTRY_START_CUP = 4
};

enum {
    TOURNAMENT_ROSTER_EDIT_NONE = 0,
    TOURNAMENT_ROSTER_EDIT_DELETE_PLAYER = 1,
    TOURNAMENT_ROSTER_EDIT_RENAME_PLAYER = 2
};

/** @ghidraAddress USA: 0x801682d0 */
extern s32 g_nTournamentEntrantCount;

/** @ghidraAddress USA: 0x8017ac00 */
extern s32 g_nTournamentRosterEditAction;

/** @ghidraAddress USA: 0x8010d39c */
extern MenuEntry g_adTournamentRosterMenuEntries[];

/** @ghidraAddress USA: 0x800f4760 */
void AdvanceTournamentRosterEntrantCount(s32 accepted);

/** @ghidraAddress USA: 0x800f47ac */
void RefreshTournamentRosterMenuSelection(void);

/** @ghidraAddress USA: 0x8004b688 */
extern RomAssetDescriptor g_adTournamentBracketBackgroundAssets[1];

/** @ghidraAddress USA: 0x8017ac10 */
extern void *g_pTournamentBracketBackgroundModel;

/** @ghidraAddress USA: 0x800f42a4 */
void LoadTournamentBracketBackgroundModel(void);

/** @ghidraAddress USA: 0x800f3680 */
void ReleaseTournamentBracketScreen(void *context);

#endif
