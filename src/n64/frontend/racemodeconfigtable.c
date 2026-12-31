#include "n64/race/racestage.h"
#include "n64/save/gamesaveread.h"

RaceProgressionStageCandidate *GetRaceModeConfigurationTable(u32 mode) {
    switch (mode) {
    case GAME_SAVE_FIRST_PROGRESSION_MODE:
        return (RaceProgressionStageCandidate *)g_adFirstProgressionStages;
    case GAME_SAVE_SECOND_PROGRESSION_MODE:
        return (RaceProgressionStageCandidate *)g_adSecondProgressionStages;
    case GAME_SAVE_THIRD_PROGRESSION_MODE:
        return (RaceProgressionStageCandidate *)g_adThirdProgressionStages;
    default:
        return 0;
    }
}
