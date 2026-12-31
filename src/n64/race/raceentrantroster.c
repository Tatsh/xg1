#include "n64/frontend/vehicleselectionupdate.h"
#include "n64/race/raceconfiguration.h"
#include "n64/save/gamesavestate.h"

void InitializeRaceEntrantRoster(s32 first, s32 second, s32 third, s32 fourth) {
    s32 count;
    s32 ai;
    s32 mode;

    if (g_sLiveGameSave.selectedRaceMode == GAME_SAVE_TOURNAMENT_MODE) {
        return;
    }
    g_sLiveGameSave.raceSetupLocalPlayerCount = 0;
    if (first) {
        count = g_sLiveGameSave.raceSetupLocalPlayerCount++;
        g_sLiveGameSave.activeEntrantProfiles[count] = &g_sLiveGameSave.primaryPlayers[0];
    }
    if (second) {
        count = g_sLiveGameSave.raceSetupLocalPlayerCount++;
        g_sLiveGameSave.activeEntrantProfiles[count] = &g_sLiveGameSave.primaryPlayers[1];
    }
    if (third) {
        count = g_sLiveGameSave.raceSetupLocalPlayerCount++;
        g_sLiveGameSave.activeEntrantProfiles[count] = &g_sLiveGameSave.primaryPlayers[2];
    }
    if (fourth) {
        count = g_sLiveGameSave.raceSetupLocalPlayerCount++;
        g_sLiveGameSave.activeEntrantProfiles[count] = &g_sLiveGameSave.primaryPlayers[3];
    }
    ai = g_sLiveGameSave.firstAiProfileIndex;
    for (count = g_sLiveGameSave.raceSetupLocalPlayerCount; count < GAME_SAVE_GRID_SLOTS; count++) {
        g_sLiveGameSave.activeEntrantProfiles[count] = &g_sLiveGameSave.aiRacers[ai];
        ai++;
        ai = ai < GAME_SAVE_AI_PROFILES ? ai : 0;
    }
    mode = g_sLiveGameSave.selectedRaceMode;
    switch (mode) {
    case RACE_CONFIGURATION_SINGLE_RACE:
    case RACE_CONFIGURATION_SOLO_LAPS:
    case RACE_CONFIGURATION_SOLO_SCORE:
        break;
    case RACE_CONFIGURATION_MULTIPLAYER_LAPS:
    case RACE_CONFIGURATION_MULTIPLAYER_SCORE:
    case RACE_CONFIGURATION_MULTIPLAYER_LABELS:
        g_sLiveGameSave.raceSetupRacerCount = g_sLiveGameSave.raceSetupLocalPlayerCount;
        break;
    case GAME_SAVE_FIRST_PROGRESSION_MODE:
    case GAME_SAVE_SECOND_PROGRESSION_MODE:
    case GAME_SAVE_THIRD_PROGRESSION_MODE:
        g_sLiveGameSave.progressionPlayerCount = g_sLiveGameSave.raceSetupLocalPlayerCount;
        break;
    }
}
