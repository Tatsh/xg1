#include "tournamentbracket.h"

#include "memory.h"
#include "menubackground.h"

void LoadTournamentBracketBackgroundModel(void) {
    void **models;

    models = LoadRelocatedLzssAsset(g_adTournamentBracketBackgroundAssets)->root;
    g_pTournamentBracketBackgroundModel = models[0];
}

void ReleaseTournamentBracketScreen(void *context) {
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
