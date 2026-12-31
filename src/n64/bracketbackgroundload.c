#include "common/memory.h"
#include "menubackground.h"
#include "tournamentbracket.h"

void LoadTournamentBracketBackgroundModel(void) {
    void **models;

    models = LoadRelocatedLzssAsset(g_adTournamentBracketBackgroundAssets)->root;
    g_pTournamentBracketBackgroundModel = models[0];
}
