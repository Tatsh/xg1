#include "common/memory.h"
#include "n64/frontend/menubackground.h"
#include "n64/tournament/tournamentbracket.h"

void ReleaseTournamentBracketScreen(void *context) {
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
