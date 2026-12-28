#include "common/memory.h"
#include "n64/menubackground.h"
#include "n64/menuentry.h"
#include "n64/tournamentroster.h"

void ReleaseTournamentRosterScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adTournamentRosterMenuEntries, context);
    ReleaseMenuEntryCallbacks(g_adTournamentRosterEntrantEntries, context);
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
