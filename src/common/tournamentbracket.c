#include "tournamentbracket.h"

#include "memory.h"
#include "menubackground.h"

void AdvanceTournamentRosterEntrantCount(s32 accepted) {
    if (accepted) {
        g_nTournamentEntrantCount = (s32)((u32)g_nTournamentEntrantCount + 1);
        if (g_nTournamentEntrantCount == TOURNAMENT_MAX_ENTRANTS) {
            SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries,
                                   TOURNAMENT_ROSTER_ENTRY_START_CUP);
        }
    }
}

void RefreshTournamentRosterMenuSelection(void) {
    if (g_nTournamentEntrantCount > 0) {
        if (g_nTournamentRosterEditAction == TOURNAMENT_ROSTER_EDIT_DELETE_PLAYER) {
            SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries,
                                   TOURNAMENT_ROSTER_ENTRY_DELETE_PLAYER);
        } else {
            SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries,
                                   TOURNAMENT_ROSTER_ENTRY_RENAME_PLAYER);
        }
    } else {
        SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries, TOURNAMENT_ROSTER_ENTRY_ADD_PLAYER);
    }
    g_nTournamentRosterEditAction = TOURNAMENT_ROSTER_EDIT_NONE;
}

void LoadTournamentBracketBackgroundModel(void) {
    void **models;

    models = LoadRelocatedLzssAsset(g_adTournamentBracketBackgroundAssets)->root;
    g_pTournamentBracketBackgroundModel = models[0];
}

void ReleaseTournamentBracketScreen(void *context) {
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
