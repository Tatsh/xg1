#include "n64/results/resultsupdate.h"

#include "n64/pak/pakfilemanager.h"

void UpdatePostRaceResultsScreen(MenuControllerInput *input, s32 active) {
    s32 update = active;
    s32 choice;
    s32 difference;
    u32 buttons;
    MenuControllerInput *selectedInput;

    if (g_nRaceResultsSavePromptStage != RESULTS_SAVE_AWAIT_INPUT &&
        g_nRaceResultsSavePromptStage != RESULTS_SAVE_COMPLETE) {
        active = 0;
    }
    if (g_nPostRaceExitConfirmationActive == RESULTS_CONFIRM_OPEN) {
        g_nPauseTransitionOpacity =
            RESULTS_OPACITY_MAX - g_nPauseTransitionOpacity < RESULTS_CONFIRM_FADE_IN_STEP ?
                RESULTS_OPACITY_MAX :
                g_nPauseTransitionOpacity + RESULTS_CONFIRM_FADE_IN_STEP;
        if (active) {
            selectedInput = input + g_nFrontendActiveControllerPort;
            buttons = selectedInput->pressedButtons;
            if (buttons & (MENU_STICK_UP | CONT_UP)) {
                if (g_nPauseMenuSelection > RESULTS_CONFIRM_CHOICE_YES) {
                    QueueSoundEffectWithControls(RESULTS_NAVIGATE_SOUND,
                                                 1.0f,
                                                 RESULTS_MENU_SOUND_VOLUME,
                                                 RESULTS_SOUND_PAN_CENTER,
                                                 0);
                }
                g_nPauseMenuSelection = RESULTS_CONFIRM_CHOICE_YES;
            } else if (buttons & (MENU_STICK_DOWN | CONT_DOWN)) {
                if (g_nPauseMenuSelection < RESULTS_CONFIRM_CHOICE_NO) {
                    QueueSoundEffectWithControls(RESULTS_NAVIGATE_SOUND,
                                                 1.0f,
                                                 RESULTS_MENU_SOUND_VOLUME,
                                                 RESULTS_SOUND_PAN_CENTER,
                                                 0);
                }
                g_nPauseMenuSelection = RESULTS_CONFIRM_CHOICE_NO;
            } else if (buttons & (CONT_A | CONT_START)) {
                QueueSoundEffectWithControls(RESULTS_ACCEPT_SOUND,
                                             1.0f,
                                             RESULTS_MENU_SOUND_VOLUME,
                                             RESULTS_SOUND_PAN_CENTER,
                                             0);
                if (g_nPauseMenuSelection > RESULTS_CONFIRM_MIDPOINT) {
                    g_nPostRacePendingMenuChoice = RESULTS_CHOICE_NONE;
                    g_nPostRaceExitConfirmationActive = RESULTS_CONFIRM_CLOSED;
                } else {
                    g_nPostRaceExitConfirmationActive = RESULTS_CONFIRM_ACCEPTED;
                }
            } else if (buttons & (CONT_B | CONT_G)) {
                QueueSoundEffectWithControls(RESULTS_ACCEPT_SOUND,
                                             1.0f,
                                             RESULTS_MENU_SOUND_VOLUME,
                                             RESULTS_SOUND_PAN_CENTER,
                                             0);
                g_nPostRaceExitConfirmationActive = RESULTS_CONFIRM_CLOSED;
                g_nPostRacePendingMenuChoice = RESULTS_CHOICE_NONE;
            }
        }
        if (g_nPauseMenuSelectionSmoothed < g_nPauseMenuSelection) {
            difference = g_nPauseMenuSelection - g_nPauseMenuSelectionSmoothed;
            if (difference < RESULTS_CONFIRM_SMOOTH_STEP) {
                g_nPauseMenuSelectionSmoothed += difference;
            } else {
                g_nPauseMenuSelectionSmoothed += RESULTS_CONFIRM_SMOOTH_STEP;
            }
        } else if (g_nPauseMenuSelectionSmoothed > g_nPauseMenuSelection) {
            difference = g_nPauseMenuSelectionSmoothed - g_nPauseMenuSelection;
            if (difference < RESULTS_CONFIRM_SMOOTH_STEP) {
                g_nPauseMenuSelectionSmoothed -= difference;
            } else {
                g_nPauseMenuSelectionSmoothed -= RESULTS_CONFIRM_SMOOTH_STEP;
            }
        }
        active = 0;
    } else {
        g_nPauseTransitionOpacity = g_nPauseTransitionOpacity < RESULTS_CONFIRM_FADE_OUT_STEP ?
                                        0 :
                                        g_nPauseTransitionOpacity - RESULTS_CONFIRM_FADE_OUT_STEP;
    }
    choice = UpdateMenuEntryInput(g_adPostRaceResultsMenuEntries, input, active);
    if (choice >= 0 && g_nPostRacePendingMenuChoice < 0) {
        g_nPostRacePendingMenuChoice = choice;
        if (g_nPostRaceMaxRowStyle == POST_RACE_ROW_POINTS && !g_nPostRacePointsViewed &&
            (choice == RESULTS_CHOICE_CONTINUE ||
             (choice == RESULTS_CHOICE_EXIT && !g_nPostRaceCanContinue))) {
            QueueSoundEffectWithControls(RESULTS_ROW_FLIP_SOUND,
                                         1.0f,
                                         RESULTS_ROW_FLIP_SOUND_VOLUME,
                                         RESULTS_SOUND_PAN_CENTER,
                                         0);
            g_anPostRaceTargetRowStyles[0] = POST_RACE_ROW_POINTS;
            g_nPostRacePendingMenuChoice = RESULTS_CHOICE_NONE;
            g_anPostRaceRowFlipAngles[0] += RESULTS_ROW_FLIP_STEP;
        } else if (g_nPostRaceMaxRowStyle == POST_RACE_ROW_LAP_TIMES &&
                   !g_nPostRaceLapTimesViewed &&
                   g_nPostRacePendingMenuChoice == RESULTS_CHOICE_CONTINUE &&
                   g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_LABELS) {
            QueueSoundEffectWithControls(RESULTS_ROW_FLIP_SOUND,
                                         1.0f,
                                         RESULTS_ROW_FLIP_SOUND_VOLUME,
                                         RESULTS_SOUND_PAN_CENTER,
                                         0);
            g_anPostRaceTargetRowStyles[0] = POST_RACE_ROW_LAP_TIMES;
            g_nPostRacePendingMenuChoice = RESULTS_CHOICE_NONE;
            g_anPostRaceRowFlipAngles[0] += RESULTS_ROW_FLIP_STEP;
        } else if (g_nRaceResultsSavePromptStage == RESULTS_SAVE_AWAIT_INPUT) {
            g_nRaceResultsSavePromptStage = RESULTS_SAVE_BEGIN;
        }
    }
    if (update && UpdateRaceResultsSavePromptSequence(input)) {
        switch (g_nPostRacePendingMenuChoice) {
        case RESULTS_CHOICE_CONTINUE:
            SetMenuTransitionParameters(RESULTS_TRANSITION_OPEN_STYLE,
                                        RESULTS_TRANSITION_OPEN_STEP,
                                        RESULTS_TRANSITION_CLOSE_STYLE,
                                        RESULTS_TRANSITION_CLOSE_STEP,
                                        RESULTS_TRANSITION_WHITE);
            AdvanceRaceModeStage();
            break;
        case RESULTS_CHOICE_EXIT:
            if (g_nPostRaceExitConfirmationActive != RESULTS_CONFIRM_OPEN) {
                if (g_nPostRaceCanContinue && !g_nPostRaceResultsAnimationPhase &&
                    !g_nPostRaceExitConfirmationActive) {
                    g_nPostRaceExitConfirmationActive = RESULTS_CONFIRM_OPEN;
                } else if (g_nPostRaceProgressionResult < 0) {
                    if (g_sPhysicsRaceConfiguration.mode == GAME_SAVE_TOURNAMENT_MODE &&
                        g_nTournamentStageIndex >=
                            g_nTournamentEntrantCount - RESULTS_TOURNAMENT_FINAL_OFFSET) {
                        g_nPostRaceProgressionResult = RESULTS_TOURNAMENT_COMPLETED;
                        g_nPostRaceProgressionPortrait =
                            g_pPostRaceResults[0].profile->vehicleIndex;
                        SetMenuTransitionParameters(RESULTS_TRANSITION_OPEN_STYLE,
                                                    RESULTS_OUTCOME_OPEN_STEP,
                                                    RESULTS_TRANSITION_CLOSE_STYLE,
                                                    RESULTS_TRANSITION_CLOSE_STEP,
                                                    RESULTS_TRANSITION_WHITE);
                        RequestMenuScreenTransition(&g_sTournamentResultsScreen, 0);
                    } else {
                        SetMusicFadeDurations(RESULTS_MUSIC_FADE_TICKS, 0);
                        RequestMusicTrack(0);
                        SetMenuTransitionParameters(RESULTS_TRANSITION_OPEN_STYLE,
                                                    RESULTS_TRANSITION_OPEN_STEP,
                                                    RESULTS_TRANSITION_CLOSE_STYLE,
                                                    RESULTS_TRANSITION_CLOSE_STEP,
                                                    RESULTS_TRANSITION_WHITE);
                        RequestMenuScreenTransition(&g_sScenePlaylistPresentationScreen, 0);
                    }
                } else {
                    SetMenuTransitionParameters(RESULTS_TRANSITION_OPEN_STYLE,
                                                RESULTS_OUTCOME_OPEN_STEP,
                                                RESULTS_OUTCOME_CLOSE_STYLE,
                                                RESULTS_OUTCOME_CLOSE_STEP,
                                                RESULTS_TRANSITION_WHITE);
                    RequestMenuScreenTransition(&g_sResultOutcomePresentationScreen, 0);
                }
            }
            break;
        case RESULTS_CHOICE_TRACK:
            g_nTrackSelectionAdvanceRaceMode = 1;
            SetMenuTransitionParameters(RESULTS_TRANSITION_OPEN_STYLE,
                                        RESULTS_TRANSITION_OPEN_STEP,
                                        RESULTS_TRANSITION_CLOSE_STYLE,
                                        RESULTS_TRANSITION_CLOSE_STEP,
                                        RESULTS_TRANSITION_WHITE);
            RequestMenuScreenTransition(&g_sTrackSelectionScreen, 0);
            break;
        default:
            if (!g_nPostRaceCanContinue || g_nPostRaceResultsAnimationPhase) {
                MenuControllerInput *exitInput = input + g_nFrontendActiveControllerPort;

                if (exitInput->pressedButtons & (CONT_B | CONT_G)) {
                    QueueSoundEffectWithControls(RESULTS_ACCEPT_SOUND,
                                                 1.0f,
                                                 RESULTS_MENU_SOUND_VOLUME,
                                                 RESULTS_SOUND_PAN_CENTER,
                                                 0);
                    g_nPostRacePendingMenuChoice = RESULTS_CHOICE_EXIT;
                }
            }
            break;
        }
    }
    if ((u32)g_nRaceResultsSavePromptStage >= RESULTS_SAVE_BEGIN &&
        g_nRaceResultsSavePromptStage != RESULTS_SAVE_COMPLETE &&
        !IsMenuScreenPresent(&g_sControllerPakFileManagerScreen)) {
        g_nPostRaceSpriteOpacity =
            g_nPostRaceSpriteOpacity + RESULTS_SAVE_SPRITE_FADE_STEP < RESULTS_OPACITY_MAX + 1 ?
                g_nPostRaceSpriteOpacity + RESULTS_SAVE_SPRITE_FADE_STEP :
                RESULTS_OPACITY_MAX;
    } else {
        g_nPostRaceSpriteOpacity =
            RESULTS_MAX(g_nPostRaceSpriteOpacity - RESULTS_SAVE_SPRITE_FADE_STEP, 0);
    }
    if (g_nRaceResultsSavePromptStage == RESULTS_SAVE_AWAIT_INPUT ||
        g_nRaceResultsSavePromptStage == RESULTS_SAVE_COMPLETE) {
        g_nPostRaceMenuOpacity =
            g_nPostRaceMenuOpacity + RESULTS_MENU_FADE_IN_STEP < RESULTS_OPACITY_MAX + 1 ?
                g_nPostRaceMenuOpacity + RESULTS_MENU_FADE_IN_STEP :
                RESULTS_OPACITY_MAX;
        if (g_nPostRaceResultsTick == 0) {
            QueueSoundEffectWithControls(
                RESULTS_OPEN_SOUND, 0.5f, RESULTS_OPEN_SOUND_VOLUME, RESULTS_SOUND_PAN_CENTER, 0);
        }
        g_nPostRaceResultsTick++;
    } else {
        g_nPostRaceMenuOpacity =
            RESULTS_MAX(g_nPostRaceMenuOpacity - RESULTS_MENU_FADE_OUT_STEP, 0);
        if (g_nPostRaceResultsTick != 0) {
            g_nPostRaceResultsTick++;
        }
    }
    UpdateResultsRowFlipCascade(input, active, RESULTS_ROW_FLIP_STEP, g_nPostRaceResultCount);
    UpdateStandaloneSceneAnimationPlayback();
}
