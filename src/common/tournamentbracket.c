#include "tournamentbracket.h"

#include "memory.h"
#include "menubackground.h"

void ReleaseTournamentBracketScreen(void *context) {
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
