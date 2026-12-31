#include "n64/results/finishranking.h"

#include "n64/race/racerphysics.h"
#include "n64/race/racerrankings.h"
#include "n64/scene/scene.h"

enum { FINISH_PROJECTION_UNAVAILABLE = -1, FINISH_PROJECTION_LAP_SHIFT = 16 };

/* shortcut: Literal-pool alignment is unresolved; recover the original unit before promotion. */
void RankRacersByProjectedFinishTime(void) {
    s32 i;
    s32 lap;
    s32 temporaryIndex;
    u32 temporaryTick;
    f32 elapsed = (f32)g_nSimulationTick;
    f32 progress;
    f32 ticksPerProgress;
    f32 lapTicks;
    f32 finishTicks;
    RacerPhysicsStateCandidate *racer;

    for (i = 0; i < g_nCollisionRacerLimit; i++) {
        racer = &g_adRacerPhysicsStates[i];
        if (!racer->finishState) {
            progress = (f32)(s32)((u32)racer->trackProbe.path.progress - RACER_LAP_PROGRESS_PERIOD);
            ticksPerProgress = elapsed / progress;
            finishTicks = ticksPerProgress * (f32)g_nRaceLapCount * (f32)RACER_LAP_PROGRESS_PERIOD;
            lapTicks = ticksPerProgress * (f32)RACER_LAP_PROGRESS_PERIOD;
            if (progress < 0.0f) {
                lapTicks = FINISH_PROJECTION_UNAVAILABLE;
                finishTicks = FINISH_PROJECTION_UNAVAILABLE;
            }
            g_adRaceFinishRecords[g_nFinishRecordCount].racerIndex = i;
            g_adRaceFinishRecords[g_nFinishRecordCount].tick = (u32)finishTicks;
            g_nFinishRecordCount++;
            for (lap = (s16)(racer->trackProbe.path.progress >> FINISH_PROJECTION_LAP_SHIFT) - 1;
                 lap < g_nRaceLapCount;
                 lap++) {
                racer->lapTicks[lap] = (s32)lapTicks;
            }
        }
    }
    for (i = 0; i < g_nFinishRecordCount; i++) {
        for (lap = 0; lap < g_nFinishRecordCount - 1; lap++) {
            if (g_adRaceFinishRecords[lap].tick > g_adRaceFinishRecords[lap + 1].tick) {
                temporaryTick = g_adRaceFinishRecords[lap].tick;
                g_adRaceFinishRecords[lap].tick = g_adRaceFinishRecords[lap + 1].tick;
                g_adRaceFinishRecords[lap + 1].tick = temporaryTick;
                temporaryIndex = g_adRaceFinishRecords[lap].racerIndex;
                g_adRaceFinishRecords[lap].racerIndex = g_adRaceFinishRecords[lap + 1].racerIndex;
                g_adRaceFinishRecords[lap + 1].racerIndex = temporaryIndex;
            }
        }
    }
}
