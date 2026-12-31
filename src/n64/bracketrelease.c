#include "common/memory.h"
#include "menubackground.h"
#include "tournamentbracket.h"

void ReleaseTournamentBracketScreen(void *context) {
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
