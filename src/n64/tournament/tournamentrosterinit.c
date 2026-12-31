#include "common/memory.h"
#include "n64/frontend/menubackground.h"
#include "n64/frontend/menuentry.h"
#include "n64/results/resultsinit.h"
#include "n64/results/tournamentresults.h"
#include "n64/tournament/tournamentroster.h"

void InitializeTournamentRosterScreen(void *context) {
    u16 raceType;

    SaveHeapCheckpoint();
    raceType = (u16)g_nTournamentRaceType;
    g_nTournamentStageIndex = -1;
    g_nTournamentRosterEditAction = TOURNAMENT_ROSTER_EDIT_NONE;
    g_nTournamentRosterLastEditAction = TOURNAMENT_ROSTER_EDIT_NONE;
    g_nTournamentRosterMainVisibility = TOURNAMENT_ROSTER_VISIBILITY_FULL;
    g_nTournamentRosterListVisibility = 0;
    g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_RACE_TYPE].transition.pendingChoice =
        raceType;
    g_adTournamentRosterMenuEntries[TOURNAMENT_ROSTER_ENTRY_RACE_TYPE].value.index = raceType;
    InitializeMenuSelectionCallbacks(g_adTournamentRosterMenuEntries, context);
    InitializeMenuSelectionCallbacks(g_adTournamentRosterEntrantEntries, context);
    SelectMenuEntryByIndex(g_adTournamentRosterMenuEntries,
                           g_nTournamentEntrantCount >= TOURNAMENT_MAX_ENTRANTS ?
                               TOURNAMENT_ROSTER_ENTRY_START_CUP :
                               TOURNAMENT_ROSTER_ENTRY_ADD_PLAYER);
    SelectMenuEntryByIndex(g_adTournamentRosterEntrantEntries, 0);
    InitializeProceduralMenuBackground(1,
                                       TOURNAMENT_HISTORY_PHASE_SCALE,
                                       TOURNAMENT_HISTORY_TEXTURE_SCALE,
                                       TOURNAMENT_HISTORY_BACKGROUND_PALETTE_RESOURCE,
                                       TOURNAMENT_HISTORY_BACKGROUND_OVERLAY_RESOURCE);
    LoadTournamentBracketBackgroundModel();
}
