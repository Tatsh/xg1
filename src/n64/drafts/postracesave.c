#include "n64/drafts/postracesave.h"

void QueuePostRaceSaveSnapshot(void *context) {
    s32 port;
    s32 i;

    port = FindUsableControllerPakPort();
    if (port < 0) {
        g_nRaceResultsSavePromptStage = POST_RACE_SAVE_NO_PAK_STAGE;
    } else if (g_nPostRacePendingSaveRequest) {
        BeginControllerPakDialogSession(context,
                                        CompletePostRaceResultsNotification,
                                        port,
                                        POST_RACE_SAVE_NOTIFICATION_TEXT,
                                        POST_RACE_SAVE_FIRST_CHOICE_TEXT,
                                        POST_RACE_SAVE_SECOND_CHOICE_TEXT,
                                        POST_RACE_SAVE_HIDDEN_CHOICE);
        g_nRaceResultsSavePromptStage = POST_RACE_SAVE_NOTIFICATION_STAGE;
    } else {
        if (g_nPostRaceSessionSavePending) {
            g_sSavedGameState.progressionMode = g_sLiveGameSave.selectedRaceMode;
            g_sSavedGameState.progressionPlayerCount = g_sLiveGameSave.progressionPlayerCount;
            g_sSavedGameState.progressionStageIndex = g_sLiveGameSave.progressionStageIndex;
            g_sSavedGameState.firstAiProfileIndex = g_sLiveGameSave.firstAiProfileIndex;
            g_sLiveGameSave.progressionVerticalSplit = g_sLiveGameSave.multiplayerVerticalSplit;
            g_sSavedGameState.progressionVerticalSplit = g_sLiveGameSave.multiplayerVerticalSplit;
            g_sLiveGameSave.progressionBikeLabelDisplayMode = g_sLiveGameSave.bikeLabelDisplayMode;
            g_sSavedGameState.progressionBikeLabelDisplayMode =
                g_sLiveGameSave.bikeLabelDisplayMode;
            g_sLiveGameSave.progressionDifficulty = g_sLiveGameSave.difficulty;
            g_sSavedGameState.progressionDifficulty = g_sLiveGameSave.difficulty;
            g_sLiveGameSave.progressionWeaponsEnabled = g_sLiveGameSave.weaponsEnabled;
            g_sSavedGameState.progressionWeaponsEnabled = g_sLiveGameSave.weaponsEnabled;
            for (i = 0; i < GAME_SAVE_GRID_SLOTS; i++) {
                g_sSavedGameState.gridSlotMap[i] = g_sLiveGameSave.gridSlotMap[i];
            }
            for (i = 0; i < GAME_SAVE_LOCAL_PROFILES; i++) {
                g_sLiveGameSave.secondaryPlayers[i] = g_sLiveGameSave.primaryPlayers[i];
                g_sSavedGameState.secondaryPlayers[i] = g_sLiveGameSave.secondaryPlayers[i];
            }
            for (i = 0; i < GAME_SAVE_AI_PROFILES; i++) {
                g_sSavedGameState.aiRacers[i] = g_sLiveGameSave.aiRacers[i];
            }
            g_sLiveGameSave.progressionResume = POST_RACE_SAVE_RESUME_ENABLED;
            g_sSavedGameState.progressionResume = POST_RACE_SAVE_RESUME_ENABLED;
        } else if (g_nPostRaceTournamentSavePending) {
            g_sSavedGameState.tournamentEntrantCount = g_sLiveGameSave.tournamentEntrantCount;
            g_sSavedGameState.tournamentStageIndex = g_sLiveGameSave.tournamentStageIndex;
            g_sSavedGameState.tournamentRaceType = g_sLiveGameSave.tournamentRaceType;
            for (i = 0; i < GAME_SAVE_CUSTOM_PROFILES; i++) {
                g_sSavedGameState.customRacers[i] = g_sLiveGameSave.customRacers[i];
            }
            g_sLiveGameSave.tournamentResume = POST_RACE_SAVE_RESUME_ENABLED;
            g_sSavedGameState.tournamentResume = POST_RACE_SAVE_RESUME_ENABLED;
            g_sSavedGameState.tournamentWeaponsEnabled = g_sLiveGameSave.weaponsEnabled;
        }
        for (i = 0; i < TRACK_RECORD_COUNT; i++) {
            g_sSavedGameState.tracks[i] = g_sLiveGameSave.tracks[i];
        }
        for (i = 0; i < GAME_SAVE_LOCAL_PROFILES; i++) {
            g_sSavedGameState.primaryPlayers[i] = g_sLiveGameSave.primaryPlayers[i];
        }
        g_sSavedGameState.soundEffectVolume = g_sLiveGameSave.soundEffectVolume;
        g_sSavedGameState.musicVolume = g_sLiveGameSave.musicVolume;
        g_sSavedGameState.multiplayerVerticalSplit = g_sLiveGameSave.multiplayerVerticalSplit;
        g_sSavedGameState.threePlayerWidePanel = g_sLiveGameSave.threePlayerWidePanel;
        g_sSavedGameState.bikeLabelDisplayMode = g_sLiveGameSave.bikeLabelDisplayMode;
        g_sSavedGameState.difficulty = g_sLiveGameSave.difficulty;
        g_sSavedGameState.weaponsEnabled = g_sLiveGameSave.weaponsEnabled;
        g_sSavedGameState.unlocks.secondSeriesUnlocked =
            g_sLiveGameSave.unlocks.secondSeriesUnlocked;
        g_sSavedGameState.unlocks.thirdSeriesUnlocked = g_sLiveGameSave.unlocks.thirdSeriesUnlocked;
        g_sSavedGameState.unlocks.secretRacerUnlocked = g_sLiveGameSave.unlocks.secretRacerUnlocked;
        g_sSavedGameState.unlocks.secretRacerLevel = g_sLiveGameSave.unlocks.secretRacerLevel;
        g_sSavedGameState.selectedRaceMode = g_sLiveGameSave.selectedRaceMode;
        g_sSavedGameState.selectedTrackIndex = g_sLiveGameSave.selectedTrackIndex;
        BeginControllerPakSaveWrite(context,
                                    AdvanceRaceResultsSavePromptStage,
                                    port,
                                    GetSerializedGameSaveSize(),
                                    ExportGameSaveSnapshot);
        g_nRaceResultsSavePromptStage = POST_RACE_SAVE_WRITE_STAGE;
    }
}
