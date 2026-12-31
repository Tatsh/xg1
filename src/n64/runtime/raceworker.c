#include "n64/runtime/raceworker.h"

#include "n64/scene/scheduledanimationupdate.h"

#define RACE_AUDIO_FULL_FADE 1.0f

void RunRaceSimulationWorkerThread(void *argument) {
    OSContPad neutralInput;
    OSMesg message;
    OSMesgQueue *replyQueue;
    OSMesgQueue *commandQueue;
    f32 audioFade = RACE_AUDIO_FULL_FADE;
    OSTime seed;
    s32 generateAi = 0;
    s32 finishCount;
    u32 pressedButtons;
    s32 previousStickY;
    s32 stickY;

    neutralInput.button = 0;
    neutralInput.stickX = 0;
    neutralInput.stickY = 0;
    seed = osGetTime();
    g_wBoundedRandomXorState = seed;
    g_wBoundedRandomAddState = seed >> 16;
    replyQueue = ((OSMesgQueue **)argument)[0];
    commandQueue = ((OSMesgQueue **)argument)[1];
    for (;;) {
        osRecvMesg(commandQueue, &message, OS_MESG_BLOCK);
        switch (((GameEventMessageHeader *)message)->type) {
        case GAME_EVENT_INITIALIZE_SESSION:
            InitializeRaceSession();
            osSendMesg(replyQueue, &g_nRaceInitializedMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_UPDATE_RACE_AND_MARK_ACTIVE:
            g_nRaceSimulationUpdateActive = 1;
            /* Fall through to the shared simulation update. */
        case GAME_EVENT_UPDATE:
            if (g_nSimulationTick - g_nRaceCountdownStartTick > RACE_WORKER_MOVEMENT_START_TICK) {
                g_nRacerMovementMode = 1;
            } else {
                switch (g_nSimulationTick) {
                case RACE_WORKER_COUNTDOWN_FIRST_TICK:
                    QueueSoundEffectWithControls(RACE_WORKER_COUNTDOWN_SOUND,
                                                 1.0f,
                                                 RACE_WORKER_COUNTDOWN_SOUND_VOLUME,
                                                 RACE_WORKER_SOUND_PAN_CENTER,
                                                 0);
                    break;
                case RACE_WORKER_COUNTDOWN_SECOND_TICK:
                    QueueSoundEffectWithControls(RACE_WORKER_COUNTDOWN_SOUND,
                                                 1.0f,
                                                 RACE_WORKER_COUNTDOWN_SOUND_VOLUME,
                                                 RACE_WORKER_SOUND_PAN_CENTER,
                                                 0);
                    break;
                case RACE_WORKER_COUNTDOWN_THIRD_TICK:
                    QueueSoundEffectWithControls(RACE_WORKER_COUNTDOWN_SOUND,
                                                 1.0f,
                                                 RACE_WORKER_COUNTDOWN_SOUND_VOLUME,
                                                 RACE_WORKER_SOUND_PAN_CENTER,
                                                 0);
                    break;
                case RACE_WORKER_MOVEMENT_START_TICK:
                    QueueSoundEffectWithControls(RACE_WORKER_START_SOUND,
                                                 1.0f,
                                                 RACE_WORKER_START_SOUND_VOLUME,
                                                 RACE_WORKER_SOUND_PAN_CENTER,
                                                 0);
                    break;
                }
            }
            if (!g_nRacePaused) {
                g_nSimulationTick++;
                if (audioFade < RACE_AUDIO_FULL_FADE) {
                    audioFade += RACE_AUDIO_FADE_IN_STEP;
                    if (audioFade > RACE_AUDIO_FULL_FADE) {
                        audioFade = RACE_AUDIO_FULL_FADE;
                    }
                    SetMusicMasterVolume((s32)(g_nConfiguredMusicVolume * audioFade));
                    SetGeneralSoundEffectVolumeScale(
                        (s32)(g_nConfiguredSoundEffectVolume * audioFade));
                }
                if (g_nChaseFormationEnabled) {
                    UpdateSixRacerChaseFormation(&g_sChaseFormationState);
                }
                for (g_nRaceSimulationRacerIndex = 0;
                     g_nRaceSimulationRacerIndex < g_nCollisionRacerLimit;
                     g_nRaceSimulationRacerIndex++) {
                    g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].racerContactFlag = 0;
                }
                for (g_nRaceSimulationRacerIndex = 0;
                     g_nRaceSimulationRacerIndex < g_nCollisionRacerLimit;
                     g_nRaceSimulationRacerIndex++) {
                    switch (g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].controlMode) {
                    case RACER_CONTROL_HUMAN:
                        g_pCurrentRacerInput =
                            (RacerPhysicsInput
                                 *)&g_adRacerControlInputs[g_nRaceSimulationRacerIndex];
                        if ((g_pCurrentRacerInput->buttons &
                             ~g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex] & CONT_START) &&
                            !g_nRaceExitRequested) {
                            g_nRacePaused = 1;
                            g_nPauseTransitionOpacity = 0;
                            g_nPauseMenuSelectionSmoothed = 0;
                            g_nPauseMenuSelection = 0;
                            g_nPauseOverlayHidden = 0;
                            g_nPauseOwnerRacerIndex = g_nRaceSimulationRacerIndex;
                            g_nPauseConfirmationSelectionSmoothed = 0;
                            g_nPauseConfirmationSelection = 0;
                            g_nPauseRestartRequested = 0;
                            g_nRumbleSuppressed = 1;
                            QueueSoundEffectWithControls(RACE_WORKER_PAUSE_ACCEPT_SOUND,
                                                         1.0f,
                                                         RACE_WORKER_MENU_SOUND_VOLUME,
                                                         RACE_WORKER_SOUND_PAN_CENTER,
                                                         0);
                        }
                        if (generateAi) {
                            g_pCurrentRacerInput =
                                (RacerPhysicsInput
                                     *)&g_adAiControlInputs[g_nRaceSimulationRacerIndex];
                            GenerateRacerAiInput(
                                g_pCurrentRacerInput,
                                &g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex],
                                &g_adRacerInputMappings[g_nRaceSimulationRacerIndex]);
                            UpdateRacerPhysicsAndControl(
                                g_pCurrentRacerInput,
                                g_nRaceSimulationRacerIndex,
                                g_nRaceSimulationRacerIndex,
                                g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex],
                                &g_adRacerInputMappings[g_nRaceSimulationRacerIndex]);
                        } else {
                            UpdateRacerPhysicsAndControl(
                                g_pCurrentRacerInput,
                                g_nRaceSimulationRacerIndex,
                                g_nRaceSimulationRacerIndex,
                                g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex],
                                &g_adRacerInputMappings[g_nRaceSimulationRacerIndex]);
                        }
                        if (g_nRacerMovementMode &&
                            !g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishState) {
                            ProcessRacerWeaponControls(
                                g_pCurrentRacerInput,
                                &g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex],
                                g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex],
                                &g_adRacerInputMappings[g_nRaceSimulationRacerIndex]);
                        } else {
                            ProcessRacerWeaponControls(
                                (RacerPhysicsInput *)&neutralInput,
                                &g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex],
                                0,
                                &g_adRacerInputMappings[g_nRaceSimulationRacerIndex]);
                        }
                        g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex] =
                            g_adRacerControlInputs[g_nRaceSimulationRacerIndex].button;
                        g_anRacerPreviousStickX[g_nRaceSimulationRacerIndex] =
                            g_adRacerControlInputs[g_nRaceSimulationRacerIndex].stickX;
                        g_anRacerPreviousStickY[g_nRaceSimulationRacerIndex] =
                            g_adRacerControlInputs[g_nRaceSimulationRacerIndex].stickY;
                        if (g_nFinishDetectionDisabled &&
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].health <= 0.0f) {
                            f32 explosionPosition[4];
                            f32 explosionDirection[4];
                            explosionPosition[0] =
                                g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].position[0];
                            explosionPosition[1] =
                                g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].position[1];
                            explosionPosition[2] =
                                g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].position[2];
                            explosionDirection[1] =
                                -g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].upVector[0];
                            explosionDirection[2] =
                                -g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].upVector[1];
                            explosionDirection[3] =
                                -g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].upVector[2];
                            CreateAreaExplosionWithDebris(explosionPosition,
                                                          explosionDirection,
                                                          RACE_WORKER_EFFECT_MAX_OPACITY,
                                                          12);
                            CreateSpinningAreaBlast(explosionPosition,
                                                    explosionDirection,
                                                    RACE_WORKER_EFFECT_MAX_OPACITY,
                                                    12);
                            g_adRaceFinishRecords[g_nFinishRecordCount].racerIndex =
                                g_nRaceSimulationRacerIndex;
                            g_adRaceFinishRecords[g_nFinishRecordCount].tick = g_nSimulationTick;
                            g_nFinishRecordCount++;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishPosition =
                                g_nFinishRecordCount;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishState = 1;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishLapTicks =
                                g_nSimulationTick;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].cameraMode = 0;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].controlMode =
                                RACER_CONTROL_ELIMINATED;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].transparency = 1;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].position[1] +=
                                RACE_ELIMINATION_HIDE_HEIGHT;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex]
                                .chassisEndpoints[0][1] += RACE_ELIMINATION_HIDE_HEIGHT;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex]
                                .chassisEndpoints[1][1] += RACE_ELIMINATION_HIDE_HEIGHT;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex]
                                .secondaryChassisPoints[0][1] += RACE_ELIMINATION_HIDE_HEIGHT;
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex]
                                .secondaryChassisPoints[1][1] += RACE_ELIMINATION_HIDE_HEIGHT;
                        }
                        break;
                    case RACER_CONTROL_AI:
                        g_pCurrentRacerInput =
                            (RacerPhysicsInput *)&g_adAiControlInputs[g_nRaceSimulationRacerIndex];
                        if (!g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishState) {
                            GenerateRacerAiInput(
                                g_pCurrentRacerInput,
                                &g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex],
                                &g_sDefaultAiInputMapping);
                        }
                        UpdateRacerPhysicsAndControl(
                            g_pCurrentRacerInput,
                            g_nRaceSimulationRacerIndex,
                            g_nRaceSimulationRacerIndex,
                            g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex],
                            &g_sDefaultAiInputMapping);
                        if (g_nRacerMovementMode &&
                            !g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishState) {
                            ProcessRacerWeaponControls(
                                g_pCurrentRacerInput,
                                &g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex],
                                g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex],
                                &g_sDefaultAiInputMapping);
                        } else {
                            ProcessRacerWeaponControls(
                                (RacerPhysicsInput *)&neutralInput,
                                &g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex],
                                0,
                                &g_sDefaultAiInputMapping);
                        }
                        g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex] =
                            g_adAiControlInputs[g_nRaceSimulationRacerIndex].button;
                        g_anRacerPreviousStickX[g_nRaceSimulationRacerIndex] =
                            g_adAiControlInputs[g_nRaceSimulationRacerIndex].stickX;
                        g_anRacerPreviousStickY[g_nRaceSimulationRacerIndex] =
                            g_adAiControlInputs[g_nRaceSimulationRacerIndex].stickY;
                        break;
                    case RACER_CONTROL_TRACK_MOTION:
                        IntegrateRacerTrackConstrainedMotion(
                            &g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex]);
                        break;
                    case 3:
                    case RACER_CONTROL_ELIMINATED:
                        break;
                    }
                    if (g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].camera) {
                        UpdateRacerFollowCamera(
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].camera, 0);
                    }
                    if (g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].raceMarkerBillboard) {
                        CameraFacingSceneBillboard *billboard =
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].raceMarkerBillboard;
                        billboard->position[0] =
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].position[0] +
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].upVector[0] *
                                RACE_MARKER_HEIGHT;
                        billboard->position[1] =
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].position[1] +
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].upVector[1] *
                                RACE_MARKER_HEIGHT;
                        billboard->position[2] =
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].position[2] +
                            g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].upVector[2] *
                                RACE_MARKER_HEIGHT;
                        billboard->color[3] =
                            (u32)(sinf((f32)((f64)(f32)g_nSimulationTick /
                                             ((f64)(f32)g_nRaceSimulationRacerIndex *
                                                  RACE_MARKER_PULSE_RACER_STEP +
                                              RACE_MARKER_PULSE_DIVISOR_BASE))) *
                                      RACE_MARKER_ALPHA_AMPLITUDE +
                                  RACE_MARKER_ALPHA_AMPLITUDE);
                    }
                }
                for (g_nRaceSimulationRacerIndex = 0;
                     g_nRaceSimulationRacerIndex < g_nCollisionRacerLimit;
                     g_nRaceSimulationRacerIndex++) {
                    if (!g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].racerContactFlag) {
                        g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishMovementFlag = 0;
                    }
                }
                SnapshotRacerAudioMotion();
                UpdateRacerProgressRankings();
                UpdateSceneObjectList();
                UpdateRacerScreenFlashDecay();
                UpdateRacerContinuousSounds();
                UpdateScheduledSceneAnimationSequences();
                if (!g_nRaceExitRequested) {
                    if (g_sPhysicsRaceConfiguration.mode == 4) {
                        finishCount = 0;
                        for (g_nRaceSimulationRacerIndex = 0;
                             g_nRaceSimulationRacerIndex < g_nRaceLocalPlayerCount;
                             g_nRaceSimulationRacerIndex++) {
                            if (g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishState) {
                                finishCount = 1;
                                break;
                            }
                        }
                        if (finishCount) {
                            g_nRaceExitRequested = 1;
                        }
                    } else if (g_nFinishDetectionDisabled) {
                        finishCount = 0;
                        for (g_nRaceSimulationRacerIndex = 0;
                             g_nRaceSimulationRacerIndex < g_nRaceLocalPlayerCount;
                             g_nRaceSimulationRacerIndex++) {
                            if (g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishState) {
                                finishCount += g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex]
                                                       .finishLapTicks +
                                                   RACE_WORKER_ELIMINATION_EXIT_DELAY_TICKS <
                                               g_nSimulationTick;
                            }
                        }
                        if (finishCount >= g_nRaceLocalPlayerCount - 1) {
                            g_nRaceExitRequested = 1;
                        }
                    } else if (g_nFinishRecordCount > 0 &&
                               g_adRaceFinishRecords[g_nFinishRecordCount - 1].tick +
                                       RACE_WORKER_FINISH_EXIT_DELAY_TICKS <
                                   (u32)g_nSimulationTick) {
                        finishCount = 1;
                        for (g_nRaceSimulationRacerIndex = 0;
                             g_nRaceSimulationRacerIndex < g_nRaceLocalPlayerCount;
                             g_nRaceSimulationRacerIndex++) {
                            finishCount &=
                                -(g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex].finishState !=
                                  0);
                        }
                        if (finishCount) {
                            g_nRaceExitRequested = 1;
                        }
                        if (g_nCollisionRacerLimit > g_nRaceLocalPlayerCount) {
                            finishCount = 0;
                            for (g_nRaceSimulationRacerIndex = 0;
                                 g_nRaceSimulationRacerIndex < g_nCollisionRacerLimit;
                                 g_nRaceSimulationRacerIndex++) {
                                finishCount += g_adRacerPhysicsStates[g_nRaceSimulationRacerIndex]
                                                   .finishState != 0;
                            }
                            if (finishCount >= g_nCollisionRacerLimit - 1) {
                                g_nRaceExitRequested = 1;
                            }
                        }
                    }
                }
                g_nPauseTransitionOpacity =
                    g_nPauseTransitionOpacity < PAUSE_OVERLAY_FADE_OUT_STEP ?
                        0 :
                        g_nPauseTransitionOpacity - PAUSE_OVERLAY_FADE_OUT_STEP;
            } else {
                if (audioFade > 0.0f) {
                    audioFade -= RACE_AUDIO_FADE_OUT_STEP;
                    if (audioFade < 0.0f) {
                        audioFade = 0.0f;
                    }
                    SetMusicMasterVolume((s32)(g_nConfiguredMusicVolume * audioFade));
                    SetGeneralSoundEffectVolumeScale(
                        (s32)(g_nConfiguredSoundEffectVolume * audioFade));
                }
                for (g_nRaceSimulationRacerIndex = 0;
                     g_nRaceSimulationRacerIndex < g_nRaceLocalPlayerCount;
                     g_nRaceSimulationRacerIndex++) {
                    if (g_nRaceSimulationRacerIndex == g_nPauseOwnerRacerIndex) {
                        previousStickY = g_anRacerPreviousStickY[g_nRaceSimulationRacerIndex];
                        if (previousStickY < 0) {
                            previousStickY = -previousStickY;
                        }
                        if (previousStickY < PAUSE_STICK_DEADZONE) {
                            stickY = g_adRacerControlInputs[g_nRaceSimulationRacerIndex].stickY;
                            if (stickY >= PAUSE_STICK_DEADZONE) {
                                if (g_nPauseMenuSelection > 0) {
                                    QueueSoundEffectWithControls(RACE_WORKER_PAUSE_NAVIGATE_SOUND,
                                                                 1.0f,
                                                                 RACE_WORKER_MENU_SOUND_VOLUME,
                                                                 RACE_WORKER_SOUND_PAN_CENTER,
                                                                 0);
                                    g_nPauseMenuSelection -= PAUSE_MENU_SELECTION_STEP;
                                }
                            } else if (stickY <= -PAUSE_STICK_DEADZONE) {
                                if (g_sPhysicsRaceConfiguration.mode == 1 &&
                                            g_nPauseConfirmationSelection <
                                                PAUSE_MENU_SELECTION_MIDPOINT ?
                                        g_nPauseMenuSelection < 2 * PAUSE_MENU_SELECTION_STEP :
                                        g_nPauseMenuSelection < PAUSE_MENU_SELECTION_STEP) {
                                    QueueSoundEffectWithControls(RACE_WORKER_PAUSE_NAVIGATE_SOUND,
                                                                 1.0f,
                                                                 RACE_WORKER_MENU_SOUND_VOLUME,
                                                                 RACE_WORKER_SOUND_PAN_CENTER,
                                                                 0);
                                    g_nPauseMenuSelection += PAUSE_MENU_SELECTION_STEP;
                                }
                            }
                        }
                        pressedButtons =
                            g_adRacerControlInputs[g_nRaceSimulationRacerIndex].button &
                            ~g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex];
                        if (pressedButtons & CONT_UP) {
                            if (g_nPauseMenuSelection > 0) {
                                QueueSoundEffectWithControls(RACE_WORKER_PAUSE_NAVIGATE_SOUND,
                                                             1.0f,
                                                             RACE_WORKER_MENU_SOUND_VOLUME,
                                                             RACE_WORKER_SOUND_PAN_CENTER,
                                                             0);
                                g_nPauseMenuSelection -= PAUSE_MENU_SELECTION_STEP;
                            }
                        } else if (pressedButtons & CONT_DOWN) {
                            if (g_sPhysicsRaceConfiguration.mode == 1 &&
                                        g_nPauseConfirmationSelection <
                                            PAUSE_MENU_SELECTION_MIDPOINT ?
                                    g_nPauseMenuSelection < 2 * PAUSE_MENU_SELECTION_STEP :
                                    g_nPauseMenuSelection < PAUSE_MENU_SELECTION_STEP) {
                                QueueSoundEffectWithControls(RACE_WORKER_PAUSE_NAVIGATE_SOUND,
                                                             1.0f,
                                                             RACE_WORKER_MENU_SOUND_VOLUME,
                                                             RACE_WORKER_SOUND_PAN_CENTER,
                                                             0);
                                g_nPauseMenuSelection += PAUSE_MENU_SELECTION_STEP;
                            }
                        } else if ((((pressedButtons & CONT_L) &&
                                     (g_adRacerControlInputs[g_nRaceSimulationRacerIndex].button &
                                      CONT_R)) ||
                                    ((pressedButtons & CONT_R) &&
                                     (g_adRacerControlInputs[g_nRaceSimulationRacerIndex].button &
                                      CONT_L))) &&
                                   (g_dwRacerInputOptions &
                                    RACE_WORKER_ALLOW_PAUSE_OVERLAY_TOGGLE)) {
                            QueueSoundEffectWithControls(RACE_WORKER_PAUSE_ACCEPT_SOUND,
                                                         1.0f,
                                                         RACE_WORKER_MENU_SOUND_VOLUME,
                                                         RACE_WORKER_SOUND_PAN_CENTER,
                                                         0);
                            g_nPauseOverlayHidden = !g_nPauseOverlayHidden;
                        } else if (g_adRacerControlInputs[g_nRaceSimulationRacerIndex].button &
                                   ~g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex] &
                                   (CONT_START | CONT_A)) {
                            QueueSoundEffectWithControls(RACE_WORKER_PAUSE_ACCEPT_SOUND,
                                                         1.0f,
                                                         RACE_WORKER_MENU_SOUND_VOLUME,
                                                         RACE_WORKER_SOUND_PAN_CENTER,
                                                         0);
                            if (g_nPauseConfirmationSelection < PAUSE_MENU_SELECTION_MIDPOINT) {
                                if (g_nPauseMenuSelection < PAUSE_MENU_SELECTION_MIDPOINT) {
                                    g_nRacePaused = 0;
                                } else {
                                    if (g_sPhysicsRaceConfiguration.mode == 1) {
                                        g_nPauseRestartRequested = g_nPauseMenuSelection <
                                                                   PAUSE_MENU_RESTART_EXIT_MIDPOINT;
                                    }
                                    g_nPauseConfirmationSelection = PAUSE_MENU_SELECTION_STEP;
                                    g_nPauseMenuSelection = PAUSE_MENU_SELECTION_STEP;
                                    goto rememberInput;
                                }
                            } else if (g_nPauseMenuSelection < PAUSE_MENU_SELECTION_MIDPOINT) {
                                if (!g_nRaceExitRequested) {
                                    g_nRaceExitRequested = 1;
                                    if (!g_nPauseRestartRequested) {
                                        g_nPauseFrontendTransitionRequested = 1;
                                    }
                                }
                            } else {
                                g_nRacePaused = 0;
                                g_nPauseRestartRequested = 0;
                            }
                            g_nRumbleSuppressed = 0;
                        }
                    }
                rememberInput:
                    g_anRacerPreviousButtons[g_nRaceSimulationRacerIndex] =
                        g_adRacerControlInputs[g_nRaceSimulationRacerIndex].button;
                    g_anRacerPreviousStickX[g_nRaceSimulationRacerIndex] =
                        g_adRacerControlInputs[g_nRaceSimulationRacerIndex].stickX;
                    g_anRacerPreviousStickY[g_nRaceSimulationRacerIndex] =
                        g_adRacerControlInputs[g_nRaceSimulationRacerIndex].stickY;
                }
                if (g_nPauseMenuSelectionSmoothed < g_nPauseMenuSelection) {
                    s32 difference = g_nPauseMenuSelection - g_nPauseMenuSelectionSmoothed;
                    if (difference < PAUSE_MENU_SELECTION_SMOOTH_STEP) {
                        g_nPauseMenuSelectionSmoothed += difference;
                    } else {
                        g_nPauseMenuSelectionSmoothed += PAUSE_MENU_SELECTION_SMOOTH_STEP;
                    }
                } else if (g_nPauseMenuSelectionSmoothed > g_nPauseMenuSelection) {
                    s32 difference = g_nPauseMenuSelectionSmoothed - g_nPauseMenuSelection;
                    if (difference < PAUSE_MENU_SELECTION_SMOOTH_STEP) {
                        g_nPauseMenuSelectionSmoothed -= difference;
                    } else {
                        g_nPauseMenuSelectionSmoothed -= PAUSE_MENU_SELECTION_SMOOTH_STEP;
                    }
                }
                if (g_nPauseConfirmationSelectionSmoothed < g_nPauseConfirmationSelection) {
                    s32 difference =
                        g_nPauseConfirmationSelection - g_nPauseConfirmationSelectionSmoothed;
                    if (difference < PAUSE_MENU_SELECTION_SMOOTH_STEP) {
                        g_nPauseConfirmationSelectionSmoothed += difference;
                    } else {
                        g_nPauseConfirmationSelectionSmoothed += PAUSE_MENU_SELECTION_SMOOTH_STEP;
                    }
                } else if (g_nPauseConfirmationSelectionSmoothed > g_nPauseConfirmationSelection) {
                    s32 difference =
                        g_nPauseConfirmationSelectionSmoothed - g_nPauseConfirmationSelection;
                    if (difference < PAUSE_MENU_SELECTION_SMOOTH_STEP) {
                        g_nPauseConfirmationSelectionSmoothed -= difference;
                    } else {
                        g_nPauseConfirmationSelectionSmoothed -= PAUSE_MENU_SELECTION_SMOOTH_STEP;
                    }
                }
                if (g_nPauseOverlayHidden) {
                    g_nPauseTransitionOpacity =
                        g_nPauseTransitionOpacity < PAUSE_OVERLAY_FADE_OUT_STEP ?
                            0 :
                            g_nPauseTransitionOpacity - PAUSE_OVERLAY_FADE_OUT_STEP;
                } else {
                    g_nPauseTransitionOpacity =
                        PAUSE_OVERLAY_OPACITY_MAX - g_nPauseTransitionOpacity <
                                PAUSE_OVERLAY_FADE_IN_STEP ?
                            PAUSE_OVERLAY_OPACITY_MAX :
                            g_nPauseTransitionOpacity + PAUSE_OVERLAY_FADE_IN_STEP;
                }
            }
            if (g_sPhysicsRaceConfiguration.mode == 12) {
                if (g_nSimulationTick > RACE_WORKER_INPUT_EXIT_TIMEOUT_TICKS) {
                    g_nRaceExitRequested = 1;
                }
                for (g_nRaceSimulationRacerIndex = 0; g_nRaceSimulationRacerIndex < 4;
                     g_nRaceSimulationRacerIndex++) {
                    if (g_adControllerPadState[g_nRaceSimulationRacerIndex].button &
                        (CONT_START | CONT_A)) {
                        g_nRaceExitRequested = 1;
                        g_nPauseFrontendTransitionRequested = 1;
                        break;
                    }
                }
            }
            if (g_nRaceExitRequested == 1) {
                osSendMesg(replyQueue, &g_nRaceExitRequestedMessage, OS_MESG_NOBLOCK);
            }
            g_nRaceSimulationUpdateActive = 0;
            g_dwLastSimulationInputButtons = g_pCurrentRacerInput->buttons;
            osSendMesg(replyQueue, &g_nRaceUpdateCompleteMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_RENDER:
            if (g_nRacePaused) {
                g_wBoundedRandomXorState = g_wSavedBoundedRandomXorState;
                g_wBoundedRandomAddState = g_wSavedBoundedRandomAddState;
            } else {
                g_wSavedBoundedRandomXorState = g_wBoundedRandomXorState;
                g_wSavedBoundedRandomAddState = g_wBoundedRandomAddState;
            }
            RenderRaceHudForViewportLayout();
            osSendMesg(replyQueue, &g_nRenderCompleteMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_EXPORT_SCREENSHOT:
            ExportMaskedBlurScreenshotTga(
                "d:\\screen",
                ((RaceWorkerGraphicsFrameCandidate *)
                     g_pDoubleBufferedGraphicsTaskMemory)[g_nGraphicsTaskBufferIndex]
                    .framebuffer,
                ((RaceWorkerGraphicsFrameCandidate *)
                     g_pDoubleBufferedGraphicsTaskMemory)[g_nGraphicsTaskBufferIndex ^ 1]
                    .framebuffer);
            osSendMesg(replyQueue, &g_nScreenshotCompleteMessage, OS_MESG_NOBLOCK);
            break;
        }
    }
}
