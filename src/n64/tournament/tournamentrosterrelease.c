#include "common/memory.h"
#include "n64/frontend/menubackground.h"
#include "n64/frontend/menuentry.h"
#include "n64/tournament/tournamentroster.h"

void ReleaseTournamentRosterScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adTournamentRosterMenuEntries, context);
    ReleaseMenuEntryCallbacks(g_adTournamentRosterEntrantEntries, context);
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
