#include "n64/race/raceinit.h"

#include "n64/scene/scheduledanimationload.h"

void InitializeRaceSession(void) {
    RaceMarkerSceneRecordCandidate copy;
    RaceMarkerSceneRecordCandidate record;
    RaceMarkerPositionCandidate position;
    RacerPhysicsModelCandidate **cachedModel;
    s32 index;
    s32 parameters;

    g_nLoadedRaceTrackIndex = g_sLiveGameSave.selectedTrackIndex;
    g_nRaceLocalPlayerCount = g_sLiveGameSave.raceSetupLocalPlayerCount;
    g_nCollisionRacerLimit = g_sLiveGameSave.raceSetupRacerCount;
    if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_SOLO_SCORE) {
        g_nChaseFormationEnabled = 1;
    } else {
        g_nChaseFormationEnabled = 0;
    }
    if (g_nLoadedRaceTrackIndex < RACE_SESSION_FIRST_NON_RACING_TRACK) {
        g_nFinishDetectionDisabled = 0;
    } else {
        g_nFinishDetectionDisabled = 1;
    }
    g_nActiveRaceViewportCount = g_nRaceLocalPlayerCount;
    if (g_nRaceLocalPlayerCount == 0) {
        if (g_nDemoRaceSequenceIndex % RACE_SESSION_DEMO_TWO_VIEW_PERIOD != 0) {
            g_nActiveRaceViewportCount = 1;
        } else if (g_nDemoRaceSequenceIndex % RACE_SESSION_DEMO_FOUR_VIEW_PERIOD != 0) {
            g_nActiveRaceViewportCount = 2;
        } else {
            g_nActiveRaceViewportCount = MAXCONTROLLERS;
        }
    }
    switch (g_nActiveRaceViewportCount) {
    case 0:
    case 1:
        g_nSplitScreenLayout = RACE_VIEWPORT_SINGLE;
        break;
    case 2:
        if (g_sLiveGameSave.multiplayerVerticalSplit) {
            g_nSplitScreenLayout = RACE_VIEWPORT_TWO_VERTICAL;
        } else {
            g_nSplitScreenLayout = RACE_VIEWPORT_TWO_HORIZONTAL;
        }
        break;
    case 3:
        if (!g_sLiveGameSave.threePlayerWidePanel) {
            g_nSplitScreenLayout = RACE_VIEWPORT_THREE_QUADRANTS;
        } else {
            if (g_sLiveGameSave.multiplayerVerticalSplit) {
                g_nSplitScreenLayout = RACE_VIEWPORT_THREE_LEFT_TALL;
            } else {
                g_nSplitScreenLayout = RACE_VIEWPORT_THREE_TOP_WIDE;
            }
        }
        break;
    case MAXCONTROLLERS:
        g_nSplitScreenLayout = RACE_VIEWPORT_FOUR;
        break;
    }
    ResetWorkHeap();
    ResetIndexedObjectPointerCache();
    g_anUnrecoveredRaceResetWords[0] = 0;
    g_anUnrecoveredRaceResetWords[1] = 0;
    g_anUnrecoveredRaceResetWords[2] = 0;
    g_anUnrecoveredRaceResetState[0] = 0;
    g_anUnrecoveredRaceResetState[1] = 0;
    g_flUnrecoveredRaceResetState = g_flInitialUnrecoveredRaceResetState;
    LoadLevelResources(g_nLoadedRaceTrackIndex);
    for (index = 0; index < g_nRaceLocalPlayerCount; index++) {
        g_adRacerInputMappings[index] =
            ((DriverSaveProfileCandidate *)g_sPhysicsRaceConfiguration.entrantProfiles[index])
                ->bindings.actions;
    }
    for (index = RACER_MODEL_ASSET_COUNT - 1; index >= 0; index--) {
        g_adRaceSessionModelCache[index] = 0;
    }
    index = 0;
    while (index < g_nCollisionRacerLimit ||
           (index < RACE_SESSION_CHASE_RACER_CAPACITY && g_nChaseFormationEnabled)) {
        if (index < g_nRaceLocalPlayerCount ||
            g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_ATTRACT) {
            parameters = g_sPhysicsRaceConfiguration.entrantProfiles[index]->vehicleIndex;
            if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_ATTRACT) {
                g_adRacerPhysicsStates[index].controlMode = RACER_CONTROL_AI;
            } else {
                g_adRacerPhysicsStates[index].controlMode = RACER_CONTROL_HUMAN;
            }
        } else if (!g_nChaseFormationEnabled) {
            parameters = g_sPhysicsRaceConfiguration.entrantProfiles[index]->vehicleIndex +
                         RACE_SESSION_AI_PARAMETER_OFFSET;
            g_adRacerPhysicsStates[index].boostStrength =
                g_adRaceAiBoostStrengths[index - g_nRaceLocalPlayerCount];
            g_adRacerPhysicsStates[index].controlMode = RACER_CONTROL_AI;
        } else {
            parameters = RACE_SESSION_CHASE_PARAMETER_INDEX;
            g_adRacerPhysicsStates[index].controlMode = RACER_CONTROL_TRACK_MOTION;
        }
        cachedModel =
            &g_adRaceSessionModelCache[g_adRaceVehicleParameters[parameters]->vehicleIndex];
        if (*cachedModel) {
            g_adRacerPhysicsStates[index].pModelRoot = *cachedModel;
        } else {
            AttachPrimaryRacerModel_8004E340(g_adRaceVehicleParameters[parameters]->vehicleIndex,
                                             (RacerState *)&g_adRacerPhysicsStates[index]);
            *cachedModel = g_adRacerPhysicsStates[index].pModelRoot;
        }
        g_adRacerPhysicsStates[index].vehicleParameters = g_adRaceVehicleParameters[parameters];
        g_adRacerPhysicsStates[index].effectsInitialized = 0;
        index++;
    }
    for (; index < RACE_SESSION_RACER_CAPACITY; index++) {
        g_adRacerPhysicsStates[index].pModelRoot = 0;
    }
    g_nFinishRecordCount = 0;
    ResetLensFlareSourceRegistry();
    ResetSharedScorePickupArtwork();
    LoadSceneObjectStream(g_pLevelRuntime->dataRoot->sceneObjectStream);
    LoadScheduledSceneAnimationSequences(g_nLoadedRaceTrackIndex);
    for (index = 0; index < g_nActiveRaceViewportCount; index++) {
        InitializeRacerCamera(&g_adRaceViewportCameras[index], &g_adRacerPhysicsStates[index]);
    }
    ConfigureSplitScreenViewports();
    for (index = 0; index < g_nCollisionRacerLimit - g_nRaceLocalPlayerCount; index++) {
        g_adAiControlInputs[index].button = 0;
        g_adAiControlInputs[index].stickX = 0;
        g_adAiControlInputs[index].stickY = 0;
    }
    g_nRacerMovementMode = 0;
    g_nRaceCountdownStartTick = g_nSchedulerRetraceCounter;
    g_nRacerMovementMode = 0;
    g_nRaceCountdownStartTick = 0;
    if (g_sPhysicsRaceConfiguration.mode != RACE_CONFIGURATION_ATTRACT) {
        g_nSimulationTick = 0;
    } else {
        g_nSimulationTick = RACE_WORKER_MOVEMENT_START_TICK + 1;
    }
    g_nUnrecoveredRaceSessionState = 0;
    g_nRacePaused = 0;
    g_nPauseTransitionOpacity = 0;
    g_nPauseMenuSelectionSmoothed = 0;
    g_nPauseMenuSelection = 0;
    g_nPauseOverlayHidden = 0;
    g_nPauseOwnerRacerIndex = 0;
    g_nPauseConfirmationSelectionSmoothed = 0;
    g_nPauseConfirmationSelection = 0;
    g_nPauseFrontendTransitionRequested = 0;
    g_nPauseRestartRequested = 0;
    g_nRumbleSuppressed = 0;
    g_nRaceExitRequested = 0;
    g_pRaceHudTextures = LoadRelocatedLzssAsset(&g_adRaceHudAssetDescriptors[0])->root;
    g_pRacerNeighborResponse = &g_adRaceDifficultyParameters[g_nRaceDifficulty].neighbor;
    if (g_nChaseFormationEnabled) {
        InitializeSixRacerChaseFormation(&g_sChaseFormationState);
        if (!(g_dwRacerInputOptions & RACE_SESSION_MARKERS_DISABLED)) {
            for (index = 1; index < g_nCollisionRacerLimit; index++) {
                FillMemoryWithByte_8005DC2C((u8 *)&record, 0, sizeof(record));
                record.kind = RACE_SESSION_MARKER_SCENE_KIND;
                record.subtype = 0;
                record.extent = g_adRaceMarkerExtents[0];
                position.values[0] = (s32)g_adRacerPhysicsStates[index].position[0];
                position.values[1] = (s32)g_adRacerPhysicsStates[index].position[1];
                position.values[2] = (s32)g_adRacerPhysicsStates[index].position[2];
                record.position = position;
                record.sizeFixed16 = 0;
                record.texture = RACE_SESSION_MARKER_TEXTURE;
                record.color[0] = g_abRaceMarkerRed[(u32)index % RACE_SESSION_MARKER_COLOR_COUNT];
                record.color[1] = g_abRaceMarkerGreen[(u32)index % RACE_SESSION_MARKER_COLOR_COUNT];
                record.color[2] = g_abRaceMarkerBlue[(u32)index % RACE_SESSION_MARKER_COLOR_COUNT];
                copy = record;
                LoadCameraFacingSceneBillboard(&copy);
                g_adRacerPhysicsStates[index].raceMarkerBillboard =
                    (CameraFacingSceneBillboard *)g_pLastAllocatedSceneObject;
            }
        }
    }
    SnapshotRacerAudioMotion();
    InitializeRacerContinuousSoundSlots();
    if (g_nActiveRaceViewportCount >= 3) {
        g_pExtraViewportMatrixBuffer =
            AllocateMainResourceArena(sizeof(SceneMatrixPair) * SCENE_MATRIX_CAPACITY);
    }
}
