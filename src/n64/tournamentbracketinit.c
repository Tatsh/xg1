#include "common/memory.h"
#include "n64/drafts/tournamentresults.h"
#include "n64/drafts/trackselectionupdate.h"
#include "n64/menubackground.h"
#include "n64/tournamentbracket.h"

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
