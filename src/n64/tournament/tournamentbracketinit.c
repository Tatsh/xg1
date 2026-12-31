#include "common/memory.h"
#include "n64/frontend/menubackground.h"
#include "n64/frontend/trackselectionupdate.h"
#include "n64/results/tournamentresults.h"
#include "n64/tournament/tournamentbracket.h"

void InitializeTournamentBracketScreen(void) {
    SaveHeapCheckpoint();
    InitializeProceduralMenuBackground(1,
                                       TOURNAMENT_HISTORY_PHASE_SCALE,
                                       TOURNAMENT_HISTORY_TEXTURE_SCALE,
                                       TOURNAMENT_HISTORY_BACKGROUND_PALETTE_RESOURCE,
                                       TOURNAMENT_HISTORY_BACKGROUND_OVERLAY_RESOURCE);
    LoadTournamentBracketBackgroundModel();
    if (g_pFrontendScreenBeforeTransition != &g_sVehicleSelectionScreen) {
        g_pTournamentBracketReturnScreen = g_pFrontendScreenBeforeTransition;
    }
}
