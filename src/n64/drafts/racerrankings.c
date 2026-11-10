#include "n64/racerrankings.h"

#include "n64/drafts/racerphysics.h"

enum { RANKING_WORK_CAPACITY = 18 };

void UpdateRacerProgressRankings(void) {
    s32 progress[RANKING_WORK_CAPACITY];
    s32 raceOrder[RANKING_WORK_CAPACITY];
    s32 lapProgress[RANKING_WORK_CAPACITY];
    s32 i;
    s32 j;
    s32 temporary;
    s32 pass;

    for (i = 0; i < g_nCollisionRacerLimit; i++) {
        RacerPhysicsStateCandidate *racer = &g_adRacerPhysicsStates[i];

        progress[i] = racer->trackProbe.path.progress;
        raceOrder[i] = i;
        lapProgress[i] = (u16)racer->trackProbe.path.progress;
        g_anLapProgressRacerOrder[i] = i;
    }
    for (i = 0, pass = 1; i < g_nCollisionRacerLimit - 1; i++, pass++) {
        for (j = 0; j < g_nCollisionRacerLimit - pass; j++) {
            if (progress[j] < progress[j + 1]) {
                temporary = progress[j + 1];
                progress[j + 1] = progress[j];
                progress[j] = temporary;
                temporary = raceOrder[j + 1];
                raceOrder[j + 1] = raceOrder[j];
                raceOrder[j] = temporary;
            }
            if (lapProgress[j] > lapProgress[j + 1]) {
                temporary = lapProgress[j + 1];
                lapProgress[j + 1] = lapProgress[j];
                lapProgress[j] = temporary;
                temporary = g_anLapProgressRacerOrder[j + 1];
                g_anLapProgressRacerOrder[j + 1] = g_anLapProgressRacerOrder[j];
                g_anLapProgressRacerOrder[j] = temporary;
            }
        }
    }
    for (i = 0; i < g_nCollisionRacerLimit; i++) {
        RacerPhysicsStateCandidate *racer = &g_adRacerPhysicsStates[raceOrder[i]];

        if (i + 1 < racer->trackProbe.racePosition) {
            racer->overtakeCount++;
        }
        racer->trackProbe.racePosition = i + 1;
        g_adRacerPhysicsStates[g_anLapProgressRacerOrder[i]].trackProbe.lapProgressOrderIndex = i;
    }
}
