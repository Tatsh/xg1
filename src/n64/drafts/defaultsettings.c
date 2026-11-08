#include "n64/drafts/defaultsettings.h"

#include "common/memory.h"

void InitializeDefaultGameSettings(void) {
    s32 index, rank;
    u32 nameIndex;
    u8 character;
    const char *name;
    char *lapName, *scoreName;
    s32 *trackFactor;

    for (index = 0, trackFactor = g_anDefaultLapTrackFactors; index < TRACK_RECORD_COUNT;
         index++, trackFactor++) {
        g_sLiveGameSave.tracks[index].unlocked = index == DEFAULT_SETTINGS_FIRST_CATEGORY_TRACK ||
                                                 index == DEFAULT_SETTINGS_SECOND_CATEGORY_TRACK ||
                                                 index == DEFAULT_SETTINGS_THIRD_CATEGORY_TRACK ||
                                                 index == DEFAULT_SETTINGS_EXTRA_TRACK;
        for (rank = 0; rank < TRACK_RECORD_RANKS; rank++) {
            nameIndex = (u32)(index * TRACK_RECORD_RANKS + rank) % GAME_SAVE_AI_PROFILES;
            g_sLiveGameSave.tracks[index].lapRecords[rank].ticks =
                *trackFactor * g_anDefaultLapRankFactors[rank];
            g_sLiveGameSave.tracks[index].scoreRecords[rank].points =
                DEFAULT_SETTINGS_TOP_SCORE - rank * DEFAULT_SETTINGS_SCORE_STEP;
            name = g_apDefaultRacerNames[nameIndex];
            lapName = g_sLiveGameSave.tracks[index].lapRecords[rank].name;
            scoreName = g_sLiveGameSave.tracks[index].scoreRecords[rank].name;
            character = (u8)*name;
            while (character) {
                name++;
                *scoreName = character;
                *lapName = character;
                character = (u8)*name;
                scoreName++;
                lapName++;
            }
            *lapName = 0;
            *scoreName = 0;
        }
    }
    g_sLiveGameSave.soundEffectVolume = DEFAULT_SETTINGS_FULL_VOLUME;
    g_sLiveGameSave.musicVolume = DEFAULT_SETTINGS_FULL_VOLUME;
    g_sLiveGameSave.multiplayerVerticalSplit = DEFAULT_SETTINGS_DISABLED;
    g_sLiveGameSave.threePlayerWidePanel = DEFAULT_SETTINGS_ENABLED;
    g_sLiveGameSave.bikeLabelDisplayMode = DEFAULT_SETTINGS_LABEL_MODE;
    g_sLiveGameSave.unlocks.secondSeriesUnlocked = DEFAULT_SETTINGS_DISABLED;
    g_sLiveGameSave.unlocks.thirdSeriesUnlocked = DEFAULT_SETTINGS_DISABLED;
    g_sLiveGameSave.unlocks.secretRacerUnlocked = DEFAULT_SETTINGS_DISABLED;
    g_sLiveGameSave.unlocks.secretRacerLevel = DEFAULT_SETTINGS_DISABLED;
    g_sLiveGameSave.difficulty = DEFAULT_SETTINGS_DIFFICULTY;
    g_sLiveGameSave.weaponsEnabled = DEFAULT_SETTINGS_ENABLED;
    g_sLiveGameSave.progressionMode = DEFAULT_SETTINGS_PROGRESSION_MODE;
    g_sLiveGameSave.progressionPlayerCount = DEFAULT_SETTINGS_PROGRESSION_PLAYERS;
    g_sLiveGameSave.progressionStageIndex = DEFAULT_SETTINGS_NO_STAGE;
    g_sLiveGameSave.progressionResume = DEFAULT_SETTINGS_DISABLED;
    g_sLiveGameSave.progressionVerticalSplit = DEFAULT_SETTINGS_DISABLED;
    g_sLiveGameSave.progressionBikeLabelDisplayMode = DEFAULT_SETTINGS_LABEL_MODE;
    g_sLiveGameSave.progressionDifficulty = DEFAULT_SETTINGS_DIFFICULTY;
    g_sLiveGameSave.progressionWeaponsEnabled = DEFAULT_SETTINGS_ENABLED;
    for (index = 0; index < GAME_SAVE_LOCAL_PROFILES; index++) {
        InitializeDriverProfile(
            &g_sLiveGameSave.primaryPlayers[index], index, DEFAULT_SETTINGS_ENABLED);
        InitializeDriverProfile(
            &g_sLiveGameSave.secondaryPlayers[index], index, DEFAULT_SETTINGS_ENABLED);
    }
    for (index = 0; index < GAME_SAVE_AI_PROFILES; index++) {
        InitializeDriverProfile(&g_sLiveGameSave.aiRacers[index], index, DEFAULT_SETTINGS_DISABLED);
    }
    g_sLiveGameSave.tournamentStageIndex = DEFAULT_SETTINGS_NO_STAGE;
    g_sLiveGameSave.firstAiProfileIndex = 0;
    g_sLiveGameSave.tournamentEntrantCount = 0;
    g_sLiveGameSave.tournamentRaceType = DEFAULT_SETTINGS_TOURNAMENT_RACE_TYPE;
    g_sLiveGameSave.tournamentResume = DEFAULT_SETTINGS_DISABLED;
    g_sLiveGameSave.tournamentWeaponsEnabled = DEFAULT_SETTINGS_ENABLED;
    for (index = 0; index < GAME_SAVE_CUSTOM_PROFILES; index++) {
        InitializeDriverProfile(
            &g_sLiveGameSave.customRacers[index], index, DEFAULT_SETTINGS_ENABLED);
        g_sLiveGameSave.customRacers[index].identity.controllerIndex =
            DEFAULT_SETTINGS_HIDDEN_CONTROLLER;
    }
    g_sLiveGameSave.selectedRaceMode = DEFAULT_SETTINGS_SELECTED_MODE;
    g_sLiveGameSave.selectedTrackIndex = DEFAULT_SETTINGS_FIRST_CATEGORY_TRACK;
    g_sLiveGameSave.raceSetupRacerCount = 0;
    g_sLiveGameSave.raceSetupLocalPlayerCount = 0;
    g_sLiveGameSave.minimumLocalPlayers = 0;
    g_sLiveGameSave.maximumLocalPlayers = 0;
    for (index = 0; index < GAME_SAVE_GRID_SLOTS; index++) {
        g_sLiveGameSave.activeEntrantProfiles[index] = &g_sLiveGameSave.aiRacers[index];
        g_sLiveGameSave.gridSlotMap[index] = index;
    }
    MoveOverlappingMemory(
        (u8 *)&g_sSavedGameState, (const u8 *)&g_sLiveGameSave, GAME_SAVE_RUNTIME_BYTES);
}
