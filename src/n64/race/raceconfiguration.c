#include "n64/race/raceconfiguration.h"

void ConfigureRaceModeAndEntrants(s32 mode) {
    s32 entrant;
    s32 index;

    g_nPreviousRaceMode = g_sLiveGameSave.selectedRaceMode;
    g_nPreviousRaceSetupTrackIndex = g_sLiveGameSave.selectedTrackIndex;
    g_nPreviousRaceDifficulty = g_sLiveGameSave.difficulty;
    g_nPreviousTwoPlayerViewportLayout = g_sLiveGameSave.multiplayerVerticalSplit;
    g_sLiveGameSave.selectedRaceMode = mode;
    g_sLiveGameSave.projectedRacerLabelMode = 0;
    g_sLiveGameSave.accelerationRaceScale = 1.0f;

    if (mode != RACE_CONFIGURATION_ATTRACT) {
        for (entrant = GAME_SAVE_LOCAL_PROFILES - 1; entrant >= 0; entrant--) {
            g_sLiveGameSave.activeEntrantProfiles[entrant] =
                &g_sLiveGameSave.primaryPlayers[entrant];
        }
        entrant = GAME_SAVE_LOCAL_PROFILES;
        g_sLiveGameSave.firstAiProfileIndex = 0;
        index = 0;
    } else {
        entrant = 0;
        index = g_nDemoRaceSequenceIndex % RACE_CONFIGURATION_DEMO_AI_VARIANTS;
    }
    for (; entrant < GAME_SAVE_GRID_SLOTS; entrant++) {
        g_sLiveGameSave.activeEntrantProfiles[entrant] = &g_sLiveGameSave.aiRacers[index];
        index++;
        index = index < GAME_SAVE_AI_PROFILES ? index : 0;
    }
    for (entrant = GAME_SAVE_GRID_SLOTS - 1; entrant >= 0; entrant--) {
        g_sLiveGameSave.gridSlotMap[entrant] = entrant;
    }
    if ((u32)g_sLiveGameSave.selectedRaceMode - GAME_SAVE_FIRST_PROGRESSION_MODE < 2 ||
        g_sLiveGameSave.selectedRaceMode == GAME_SAVE_THIRD_PROGRESSION_MODE ||
        g_sLiveGameSave.selectedRaceMode == RACE_CONFIGURATION_SINGLE_RACE) {
        if (g_sLiveGameSave.difficulty == RACE_CONFIGURATION_MEDIUM_DIFFICULTY) {
            g_sLiveGameSave.gridSlotMap[0] = RACE_CONFIGURATION_MEDIUM_GRID_FIRST;
            g_sLiveGameSave.gridSlotMap[RACE_CONFIGURATION_MEDIUM_GRID_FIRST] = 0;
            g_sLiveGameSave.gridSlotMap[RACE_CONFIGURATION_MEDIUM_GRID_SECOND] = 1;
            g_sLiveGameSave.gridSlotMap[1] = RACE_CONFIGURATION_MEDIUM_GRID_SECOND;
        } else if (g_sLiveGameSave.difficulty == RACE_CONFIGURATION_HIGH_DIFFICULTY) {
            g_sLiveGameSave.gridSlotMap[0] = RACE_CONFIGURATION_HIGH_GRID_FIRST;
            g_sLiveGameSave.gridSlotMap[RACE_CONFIGURATION_HIGH_GRID_FIRST] = 0;
            g_sLiveGameSave.gridSlotMap[RACE_CONFIGURATION_HIGH_GRID_SECOND] = 1;
            g_sLiveGameSave.gridSlotMap[1] = RACE_CONFIGURATION_HIGH_GRID_SECOND;
        }
    }
    for (entrant = 0; entrant < GAME_SAVE_LOCAL_PROFILES; entrant++) {
        g_sLiveGameSave.primaryPlayers[entrant].identity.points = 0;
        for (index = 0; index < GAME_SAVE_GRID_SLOTS; index++) {
            g_sLiveGameSave.primaryPlayers[entrant].identity.finishPlaceCounts[index] = 0;
        }
    }
    for (entrant = 0; entrant < GAME_SAVE_AI_PROFILES; entrant++) {
        g_sLiveGameSave.aiRacers[entrant].identity.points = 0;
        for (index = 0; index < GAME_SAVE_GRID_SLOTS; index++) {
            g_sLiveGameSave.aiRacers[entrant].identity.finishPlaceCounts[index] = 0;
        }
    }
    if (mode == GAME_SAVE_THIRD_PROGRESSION_MODE) {
        g_sLiveGameSave.firstAiProfileIndex = RACE_CONFIGURATION_THIRD_SERIES_AI;
    } else if (mode == GAME_SAVE_SECOND_PROGRESSION_MODE) {
        g_sLiveGameSave.firstAiProfileIndex = RACE_CONFIGURATION_SECOND_SERIES_AI;
    } else if (mode != RACE_CONFIGURATION_ATTRACT) {
        g_sLiveGameSave.firstAiProfileIndex = 0;
    }

    switch (mode) {
    case RACE_CONFIGURATION_SINGLE_RACE:
        g_sLiveGameSave.projectedRacerLabelMode = g_sLiveGameSave.bikeLabelDisplayMode;
        /* fall through */
    case RACE_CONFIGURATION_SOLO_LAPS:
    case RACE_CONFIGURATION_SOLO_SCORE:
        g_sLiveGameSave.raceSetupRacerCount =
            mode == RACE_CONFIGURATION_SINGLE_RACE ? GAME_SAVE_GRID_SLOTS : 1;
        g_sLiveGameSave.raceSetupLocalPlayerCount = 1;
        g_sLiveGameSave.minimumLocalPlayers = 1;
        g_sLiveGameSave.maximumLocalPlayers = 1;
        RequestMenuScreenTransition(&g_sTrackSelectionScreen, 0);
        break;
    case RACE_CONFIGURATION_MULTIPLAYER_LAPS:
    case RACE_CONFIGURATION_MULTIPLAYER_SCORE:
        g_sLiveGameSave.minimumLocalPlayers = RACE_CONFIGURATION_MINIMUM_MULTIPLAYER;
        g_sLiveGameSave.raceSetupRacerCount = 0;
        g_sLiveGameSave.raceSetupLocalPlayerCount = 0;
        g_sLiveGameSave.maximumLocalPlayers = GAME_SAVE_LOCAL_PROFILES;
        RequestMenuScreenTransition(&g_sTrackSelectionScreen, 0);
        break;
    case RACE_CONFIGURATION_MULTIPLAYER_LABELS:
        g_sLiveGameSave.projectedRacerLabelMode = 1;
        g_sLiveGameSave.minimumLocalPlayers = RACE_CONFIGURATION_MINIMUM_MULTIPLAYER;
        g_sLiveGameSave.raceSetupRacerCount = 0;
        g_sLiveGameSave.raceSetupLocalPlayerCount = 0;
        g_sLiveGameSave.maximumLocalPlayers = GAME_SAVE_LOCAL_PROFILES;
        RequestMenuScreenTransition(&g_sTrackSelectionScreen, 0);
        break;
    case GAME_SAVE_FIRST_PROGRESSION_MODE:
    case GAME_SAVE_SECOND_PROGRESSION_MODE:
    case GAME_SAVE_THIRD_PROGRESSION_MODE:
        g_sLiveGameSave.raceSetupRacerCount = GAME_SAVE_GRID_SLOTS;
        g_sLiveGameSave.progressionMode = mode;
        g_sLiveGameSave.progressionPlayerCount = 0;
        g_sLiveGameSave.progressionStageIndex = RACE_CONFIGURATION_UNSTARTED_STAGE;
        g_sLiveGameSave.progressionResume = 0;
        AdvanceRaceModeStage();
        break;
    case GAME_SAVE_TOURNAMENT_MODE:
        g_sLiveGameSave.raceSetupRacerCount = RACE_CONFIGURATION_TOURNAMENT_RACERS;
        g_sLiveGameSave.tournamentEntrantCount = 0;
        g_sLiveGameSave.tournamentStageIndex = RACE_CONFIGURATION_UNSTARTED_STAGE;
        g_sLiveGameSave.tournamentResume = 0;
        for (entrant = 0; entrant < GAME_SAVE_CUSTOM_PROFILES; entrant++) {
            g_sLiveGameSave.customRacers[entrant].identity.points =
                RACE_CONFIGURATION_UNUSED_TOURNAMENT_POINTS;
            g_sLiveGameSave.customRacers[entrant].identity.resultRating = 0;
            g_sLiveGameSave.customRacers[entrant].identity.controllerIndex =
                RACE_CONFIGURATION_UNASSIGNED_CONTROLLER;
        }
        RequestMenuScreenTransition(&g_sTournamentRosterScreen, 0);
        break;
    case GAME_SAVE_RESUME_PROGRESSION_MODE:
        if (g_sSavedGameState.progressionResume != 0) {
            g_sLiveGameSave.raceSetupRacerCount = GAME_SAVE_GRID_SLOTS;
            g_sLiveGameSave.progressionResume = 1;
            g_sLiveGameSave.selectedRaceMode = g_sSavedGameState.progressionMode;
            g_sLiveGameSave.progressionMode = g_sSavedGameState.progressionMode;
            g_sLiveGameSave.progressionPlayerCount = g_sSavedGameState.progressionPlayerCount;
            g_sLiveGameSave.progressionStageIndex = g_sSavedGameState.progressionStageIndex;
            g_sLiveGameSave.progressionVerticalSplit = g_sSavedGameState.progressionVerticalSplit;
            g_sLiveGameSave.multiplayerVerticalSplit = g_sSavedGameState.progressionVerticalSplit;
            g_sLiveGameSave.progressionBikeLabelDisplayMode =
                g_sSavedGameState.progressionBikeLabelDisplayMode;
            g_sLiveGameSave.bikeLabelDisplayMode =
                g_sSavedGameState.progressionBikeLabelDisplayMode;
            g_sLiveGameSave.progressionDifficulty = g_sSavedGameState.progressionDifficulty;
            g_sLiveGameSave.difficulty = g_sSavedGameState.progressionDifficulty;
            g_sLiveGameSave.progressionWeaponsEnabled = g_sSavedGameState.progressionWeaponsEnabled;
            g_sLiveGameSave.weaponsEnabled = g_sSavedGameState.progressionWeaponsEnabled;
            for (entrant = 0; entrant < GAME_SAVE_GRID_SLOTS; entrant++) {
                g_sLiveGameSave.gridSlotMap[entrant] = g_sSavedGameState.gridSlotMap[entrant];
            }
            for (entrant = 0; entrant < GAME_SAVE_LOCAL_PROFILES; entrant++) {
                g_sLiveGameSave.primaryPlayers[entrant] =
                    g_sSavedGameState.secondaryPlayers[entrant];
                g_sLiveGameSave.secondaryPlayers[entrant] =
                    g_sSavedGameState.secondaryPlayers[entrant];
            }
            for (entrant = 0; entrant < GAME_SAVE_AI_PROFILES; entrant++) {
                g_sLiveGameSave.aiRacers[entrant] = g_sSavedGameState.aiRacers[entrant];
            }
            g_sLiveGameSave.firstAiProfileIndex = g_sSavedGameState.firstAiProfileIndex;
            for (entrant = 0; entrant < g_sLiveGameSave.progressionPlayerCount; entrant++) {
                g_sLiveGameSave.activeEntrantProfiles[entrant] =
                    &g_sLiveGameSave.primaryPlayers[entrant];
            }
            index = g_sLiveGameSave.firstAiProfileIndex;
            for (; entrant < GAME_SAVE_GRID_SLOTS; entrant++) {
                g_sLiveGameSave.activeEntrantProfiles[entrant] = &g_sLiveGameSave.aiRacers[index];
                index++;
                index = index < GAME_SAVE_AI_PROFILES ? index : 0;
            }
            AdvanceRaceModeStage();
        } else {
            QueueSoundEffectWithControls(RACE_CONFIGURATION_RESUME_ERROR_SOUND,
                                         1.0f,
                                         RACE_CONFIGURATION_FULL_VOLUME,
                                         RACE_CONFIGURATION_CENTRE_PAN,
                                         0);
        }
        break;
    case GAME_SAVE_RESUME_TOURNAMENT_MODE:
        if (g_sSavedGameState.tournamentResume != 0) {
            g_sLiveGameSave.raceSetupRacerCount = RACE_CONFIGURATION_TOURNAMENT_RACERS;
            g_sLiveGameSave.selectedRaceMode = GAME_SAVE_TOURNAMENT_MODE;
            g_sLiveGameSave.tournamentResume = 1;
            g_sLiveGameSave.tournamentEntrantCount = g_sSavedGameState.tournamentEntrantCount;
            g_sLiveGameSave.tournamentStageIndex = g_sSavedGameState.tournamentStageIndex;
            g_sLiveGameSave.tournamentRaceType = g_sSavedGameState.tournamentRaceType;
            g_sLiveGameSave.tournamentWeaponsEnabled = g_sSavedGameState.tournamentWeaponsEnabled;
            g_sLiveGameSave.weaponsEnabled = g_sSavedGameState.tournamentWeaponsEnabled;
            for (entrant = 0; entrant < GAME_SAVE_CUSTOM_PROFILES; entrant++) {
                g_sLiveGameSave.customRacers[entrant] = g_sSavedGameState.customRacers[entrant];
            }
            AdvanceRaceModeStage();
        } else {
            QueueSoundEffectWithControls(RACE_CONFIGURATION_RESUME_ERROR_SOUND,
                                         1.0f,
                                         RACE_CONFIGURATION_FULL_VOLUME,
                                         RACE_CONFIGURATION_CENTRE_PAN,
                                         0);
        }
        break;
    case RACE_CONFIGURATION_ATTRACT:
        g_sLiveGameSave.raceSetupLocalPlayerCount = 0;
        g_sLiveGameSave.difficulty = 0;
        g_sLiveGameSave.raceSetupRacerCount = RACE_CONFIGURATION_DEMO_RACERS;
        g_sLiveGameSave.multiplayerVerticalSplit =
            g_nDemoRaceSequenceIndex % RACE_CONFIGURATION_DEMO_LAYOUT_PERIOD ==
            RACE_CONFIGURATION_DEMO_VERTICAL_INDEX;
        g_sLiveGameSave.selectedTrackIndex =
            (g_nDemoRaceSequenceIndex * RACE_CONFIGURATION_DEMO_TRACK_GROUP +
             (g_nDemoRaceSequenceIndex / RACE_CONFIGURATION_DEMO_TRACK_GROUP) %
                 RACE_CONFIGURATION_DEMO_TRACK_GROUP) %
            RACE_CONFIGURATION_DEMO_TRACK_COUNT;
        PrepareRaceInterfaceTextAndCheats(1);
        g_nDemoRaceSequenceIndex++;
        break;
    }
}
