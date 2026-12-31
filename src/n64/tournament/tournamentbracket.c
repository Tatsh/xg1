#include "n64/tournament/tournamentbracket.h"

void AdvanceTournamentRosterEntrantCount(s32 accepted, void *context) {
    if (accepted) {
        g_nTournamentEntrantCount = (s32)((u32)g_nTournamentEntrantCount + 1);
        if (g_nTournamentEntrantCount == TOURNAMENT_MAX_ENTRANTS) {
            SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries,
                                   TOURNAMENT_ROSTER_ENTRY_START_CUP);
        }
    }
}

void RefreshTournamentRosterMenuSelection(s32 accepted, void *context) {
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
