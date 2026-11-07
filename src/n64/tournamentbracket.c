#include "tournamentbracket.h"

#include "common/memory.h"
#include "menubackground.h"

void CollectTournamentBracketLeafEntrants(
    s32 entrantCount, s32 node, s32 *count, s32 *entrants, s32 *match) {
    s32 matchIndex;

    if (node < entrantCount) {
        entrants[*count] = node;
        (*count)++;
        if (match != 0) {
            *match = TOURNAMENT_MATCH_NONE;
        }
    } else {
        matchIndex = node - entrantCount;
        CollectTournamentBracketLeafEntrants(entrantCount, matchIndex * 2, count, entrants, 0);
        CollectTournamentBracketLeafEntrants(
            entrantCount, (matchIndex * 2) | 1, count, entrants, 0);
        if (match != 0) {
            *match = matchIndex;
        }
    }
}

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

void LoadTournamentBracketBackgroundModel(void) {
    void **models;

    models = LoadRelocatedLzssAsset(g_adTournamentBracketBackgroundAssets)->root;
    g_pTournamentBracketBackgroundModel = models[0];
}

void ReleaseTournamentBracketScreen(void *context) {
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
