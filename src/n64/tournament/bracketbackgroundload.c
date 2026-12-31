#include "common/memory.h"
#include "n64/frontend/menubackground.h"
#include "n64/tournament/tournamentbracket.h"

void LoadTournamentBracketBackgroundModel(void) {
    void **models;

    models = LoadRelocatedLzssAsset(g_adTournamentBracketBackgroundAssets)->root;
    g_pTournamentBracketBackgroundModel = models[0];
}
