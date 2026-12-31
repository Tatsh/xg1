#include "n64/results/tournamentresults.h"
#include "n64/save/gamesavestate.h"

#ifndef XG1_TOURNAMENT_REMOVE_DEFINITION
#define XG1_TOURNAMENT_REMOVE_DEFINITION
#endif

XG1_TOURNAMENT_REMOVE_DEFINITION void
RemoveEliminatedTournamentEntrants(s32 *count, s32 *entrants, s32 stage) {
    s32 unchanged;
    s32 index;
    s32 shift;
    s32 entrant;

    do {
        unchanged = 1;
        for (index = 0; index < *count; index++) {
            entrant = entrants[index];
            if (g_sLiveGameSave.customRacers[entrant].identity.points < stage) {
                for (shift = index; shift < *count - 1; shift++) {
                    entrants[shift] = entrants[shift + 1];
                }
                --*count;
                unchanged = 0;
                break;
            }
        }
    } while (!unchanged);
}
