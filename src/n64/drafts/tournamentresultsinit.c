#include "common/memory.h"
#include "n64/drafts/resultsupdate.h"
#include "n64/drafts/tournamentresults.h"
#include "n64/resultsborder.h"

void InitializeTournamentResultsScreen(void) {
    s32 selected = 0;
    s32 index;
    s32 remaining;

    SaveHeapCheckpoint();
    InitializeProceduralMenuBackground(1,
                                       TOURNAMENT_HISTORY_PHASE_SCALE,
                                       TOURNAMENT_HISTORY_TEXTURE_SCALE,
                                       TOURNAMENT_HISTORY_BACKGROUND_PALETTE_RESOURCE,
                                       TOURNAMENT_HISTORY_BACKGROUND_OVERLAY_RESOURCE);
    g_wResultsResourceHandle = LoadResourceWithMovableHandle(POST_RACE_RESULTS_RESOURCE);
    g_nPostRaceResultsTick = 0;
    for (index = 0; index < g_sLiveGameSave.tournamentEntrantCount; index++) {
        if (g_sLiveGameSave.tournamentStageIndex <
            g_sLiveGameSave.customRacers[index].identity.points) {
            selected = index;
            break;
        }
    }
    for (index = 0; index < RESULTS_CASCADE_ROW_CAPACITY; index++) {
        g_adPostRaceResultRowStyles[index] = selected;
        g_anPostRaceTargetRowStyles[index] = selected;
        g_anPostRaceRowFlipAngles[index] = 0;
    }
    g_nTournamentHistoryRoundCount = TOURNAMENT_HISTORY_MAX_ROUNDS;
    remaining = RESULTS_CASCADE_ROW_CAPACITY;
    while (remaining >= g_sLiveGameSave.tournamentEntrantCount) {
        g_nTournamentHistoryRoundCount--;
        remaining /= 2;
    }
    g_nPostRaceMaxRowStyle = g_sLiveGameSave.tournamentEntrantCount - 1;
    QueueSoundEffectWithControls(
        RESULTS_OPEN_SOUND, 0.5f, RESULTS_OPEN_SOUND_VOLUME, RESULTS_SOUND_PAN_CENTER, 0);
    LoadTournamentBracketBackgroundModel();
}
