#include "n64/drafts/gamesaveread.h"
#include "n64/drafts/raceconfiguration.h"
#include "n64/drafts/racestage.h"
#include "n64/drafts/resultsinit.h"

enum { RACE_PROGRESSION_TOURNAMENT_FINAL_OFFSET = 2 };

s32 HasRemainingRaceProgression(void) {
    const RaceProgressionStageCandidate *stages;

    switch (g_sPhysicsRaceConfiguration.mode) {
    case GAME_SAVE_FIRST_PROGRESSION_MODE:
    case GAME_SAVE_SECOND_PROGRESSION_MODE:
    case GAME_SAVE_THIRD_PROGRESSION_MODE:
        switch ((u32)g_sPhysicsRaceConfiguration.mode) {
        case GAME_SAVE_FIRST_PROGRESSION_MODE:
            stages = g_adFirstProgressionStages;
            break;
        case GAME_SAVE_SECOND_PROGRESSION_MODE:
            stages = g_adSecondProgressionStages;
            break;
        case GAME_SAVE_THIRD_PROGRESSION_MODE:
            stages = g_adThirdProgressionStages;
            break;
        default:
            stages = 0;
        }
        return stages[g_nRaceProgressionStageIndex + 1].trackIndex >= 0;
    case GAME_SAVE_TOURNAMENT_MODE:
        return g_nTournamentStageIndex <
               g_nTournamentEntrantCount - RACE_PROGRESSION_TOURNAMENT_FINAL_OFFSET;
    case RACE_CONFIGURATION_SINGLE_RACE:
    case RACE_CONFIGURATION_SOLO_LAPS:
    case RACE_CONFIGURATION_SOLO_SCORE:
    case RACE_CONFIGURATION_MULTIPLAYER_LAPS:
    case RACE_CONFIGURATION_MULTIPLAYER_SCORE:
    case RACE_CONFIGURATION_MULTIPLAYER_LABELS:
        return 1;
    default:
        return 0;
    }
}
