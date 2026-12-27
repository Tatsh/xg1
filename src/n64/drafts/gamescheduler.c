#include "gamescheduler.h"

#include "n64/gamesavestate.h"
#include "n64/transitionpattern.h"

void RunGameTaskScheduler(void *argument) {
    s32 graphicsYielded = 0;
    s32 audioFramePending = 0;
    s32 audioYieldRequested = 0;
    RaceWorkerGraphicsFrameCandidate *pendingFrame = 0;
    s32 raceState = SCHEDULER_WORKER_NEEDS_INITIALIZATION;
    s32 menuState;
    s32 pendingUpdates = 0;
    s32 rendering = 0;
    s32 frameAvailable = 1;
    s32 pendingBytes = 0;
    s32 i;

    g_nSchedulerBlackoutRetraces = 0;
    g_nScreenshotCapturePhase = 0;
    InitializeDefaultGameSettings();
    ResetWorkHeap();
    g_pDoubleBufferedGraphicsTaskMemory = AllocateMainResourceArena(
        sizeof(RaceWorkerGraphicsFrameCandidate) * SCHEDULER_GRAPHICS_BUFFER_COUNT);
    InitializeGameAudioRuntime();
    LoadAndRelocateFontDatabase();
    AllocateSceneMatrixBuffer();
    g_pHeapResetBase = g_pWorkHeapCursor;
    osCreateMesgQueue(&g_adPiDmaCompletionQueue, g_apPiDmaMessages, TASK_THREAD_MESSAGE_CAPACITY);
    while (osRecvMesg(&g_adGameEventQueue, &g_pMainSchedulerReceivedMessage, OS_MESG_NOBLOCK) !=
           -1) {
    }
    while (osRecvMesg(&g_adSchedulerAuxiliaryQueue,
                      &g_pMainSchedulerReceivedMessage,
                      OS_MESG_NOBLOCK) != -1) {
    }
    g_nInitializeSessionMessage = GAME_EVENT_INITIALIZE_SESSION;
    g_nUpdateMessage = GAME_EVENT_UPDATE;
    g_nUpdateRaceAndMarkActiveMessage = GAME_EVENT_UPDATE_RACE_AND_MARK_ACTIVE;
    g_nRenderMessage = GAME_EVENT_RENDER;
    g_nControllerReadCompleteMessage = GAME_EVENT_CONTROLLER_INPUT_READY;
    g_nControllerBusAvailableMessage = GAME_EVENT_CONTROLLER_BUS_AVAILABLE;
    ((RaceWorkerGraphicsFrameCandidate *)g_pDoubleBufferedGraphicsTaskMemory)[0].framebuffer =
        g_awRaceFramebuffer0;
    ((RaceWorkerGraphicsFrameCandidate *)g_pDoubleBufferedGraphicsTaskMemory)[1].framebuffer =
        g_awRaceFramebuffer1;
    g_nSchedulerControllerPort = g_nSelectedControllerPort;
    if (g_nSchedulerControllerPort < 0) {
        g_bSchedulerControllerReadEnabled = 0;
    } else {
        g_bSchedulerControllerReadEnabled = 1;
    }
    g_nGraphicsTaskBufferIndex = 0;
    menuState = SCHEDULER_WORKER_INITIALIZING;
    BeginRaceGraphicsFrame(g_pDoubleBufferedGraphicsTaskMemory, 0);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    GPACK_RGBA5551(0, 0, 0, 1) * SCHEDULER_FILL_COLOR_HALFWORD_REPEAT);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_NOOP, G_RM_NOOP2);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++,
                     0,
                     0,
                     SCHEDULER_SCREEN_WIDTH - 1,
                     SCHEDULER_SCREEN_HEIGHT - 1);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    FinishMenuDisplayList();
    osCreateMesgQueue(&g_adRaceSimulationCommandQueue,
                      g_apRaceSimulationCommandMessages,
                      TASK_THREAD_MESSAGE_CAPACITY);
    g_adRaceSimulationThreadContext.replyQueue = &g_adGameEventQueue;
    g_adRaceSimulationThreadContext.commandQueue = &g_adRaceSimulationCommandQueue;
    osCreateThread(&g_adRaceSimulationThread,
                   RACE_SIMULATION_THREAD_ID,
                   RunRaceSimulationWorkerThread,
                   &g_adRaceSimulationThreadContext,
                   g_abRaceSimulationThreadStackEnd,
                   RACE_SIMULATION_THREAD_PRIORITY);
    osStartThread(&g_adRaceSimulationThread);
    StartMenuTaskThread(&g_adGameEventQueue);
    StartControllerPakWorkerThread(&g_adSerialEventQueue);
    osSendMesg(&g_adMenuTaskCommandQueue, &g_nInitializeSessionMessage, OS_MESG_NOBLOCK);
    SubmitAudioFrameAndRecycleDma(0);
    BuildNextAudioFrameTask();
    for (;;) {
        osRecvMesg(&g_adGameEventQueue, &g_pMainSchedulerReceivedMessage, OS_MESG_BLOCK);
        switch (((GameEventMessageHeader *)g_pMainSchedulerReceivedMessage)->type) {
        case GAME_EVENT_RETRACE:
            ++g_nSchedulerRetraceCounter;
            if (g_nSchedulerBlackoutRetraces) {
                ++g_nSchedulerBlackoutRetraces;
                if (g_nSchedulerBlackoutRetraces == SCHEDULER_BLACKOUT_RETRACE) {
                    osViSetXScale(1.0f);
                    osViSetYScale(1.0f);
                    osViBlack(1);
                }
            }
            if (g_bSchedulerControllerReadEnabled) {
                if (g_bControllerPakOperationNeedsControllerBus) {
                    g_bSchedulerControllerBusYieldAcknowledged = 1;
                    g_bSchedulerControllerReadEnabled = 0;
                    osSendMesg(
                        &g_adSerialEventQueue, &g_nControllerReadRequestMessage, OS_MESG_NOBLOCK);
                } else if (!g_bControllerPakWorkerWaitingForOperation &&
                           g_bControllerPakWorkerWaitingForNotification) {
                    osSendMesg(
                        &g_adControllerPakNotificationQueue, &g_nUpdateMessage, OS_MESG_NOBLOCK);
                }
            }
            if (audioYieldRequested) {
                osSendMesg(&g_adGameEventQueue, &g_dwSpCompleteMessage, OS_MESG_NOBLOCK);
            }
            if (!audioFramePending && g_bGraphicsRspTaskDispatchEnabled) {
                if (g_pCurrentRspGraphicsTask) {
                    audioYieldRequested = 1;
                    osSpTaskYield();
                } else {
                    osSendMesg(&g_adGameEventQueue, &g_dwSpCompleteMessage, OS_MESG_NOBLOCK);
                    audioYieldRequested = 1;
                }
                audioFramePending = 1;
            }
            if (frameAvailable &&
                ((g_nGraphicsDispatchTickCounter >= SCHEDULER_MIN_RENDER_RETRACES) & !rendering) &&
                (!(raceState & SCHEDULER_WORKER_RENDERING) |
                 (pendingUpdates < SCHEDULER_MIN_RENDER_RETRACES)) &&
                !(menuState & SCHEDULER_WORKER_RENDER_BLOCKED) &&
                g_nSchedulerBlackoutRetraces < SCHEDULER_BLACKOUT_RETRACE) {
                if (g_nScreenshotCapturePhase == SCHEDULER_SCREENSHOT_READY_PHASE) {
                    osSendMesg(&g_adRaceSimulationCommandQueue,
                               &g_nExportScreenshotMessage,
                               OS_MESG_NOBLOCK);
                    ++g_nScreenshotCapturePhase;
                }
                if (g_nScreenshotCapturePhase < SCHEDULER_SCREENSHOT_READY_PHASE) {
                    frameAvailable = 0;
                    pendingFrame =
                        &((RaceWorkerGraphicsFrameCandidate *)
                              g_pDoubleBufferedGraphicsTaskMemory)[g_nGraphicsTaskBufferIndex];
                    pendingBytes =
                        (g_pGraphicsCommandWriteCursor - pendingFrame->commands) * sizeof(Gfx);
                    if (!audioFramePending) {
                        osSendMesg(&g_adGameEventQueue, &g_dwSpCompleteMessage, OS_MESG_NOBLOCK);
                    }
                    g_nGraphicsTaskBufferIndex ^= 1;
                    BeginRaceGraphicsFrame(
                        &((RaceWorkerGraphicsFrameCandidate *)
                              g_pDoubleBufferedGraphicsTaskMemory)[g_nGraphicsTaskBufferIndex],
                        0);
                    if (!(raceState & ~SCHEDULER_WORKER_UPDATING)) {
                        raceState |= SCHEDULER_WORKER_RENDERING;
                    }
                    if (!menuState) {
                        menuState = SCHEDULER_WORKER_RENDERING;
                    }
                    if (raceState & SCHEDULER_WORKER_RENDERING) {
                        osSendMesg(
                            &g_adRaceSimulationCommandQueue, &g_nRenderMessage, OS_MESG_NOBLOCK);
                    } else if (menuState & SCHEDULER_WORKER_RENDERING) {
                        osSendMesg(&g_adMenuTaskCommandQueue, &g_nRenderMessage, OS_MESG_NOBLOCK);
                    } else {
                        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                        gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                                        GPACK_RGBA5551(0, 0, 0, 1) *
                                            SCHEDULER_FILL_COLOR_HALFWORD_REPEAT);
                        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
                        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_NOOP, G_RM_NOOP2);
                        gDPFillRectangle(g_pGraphicsCommandWriteCursor++,
                                         0,
                                         0,
                                         SCHEDULER_SCREEN_WIDTH - 1,
                                         SCHEDULER_SCREEN_HEIGHT - 1);
                        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
                        osSendMesg(&g_adGameEventQueue, &g_nRenderCompleteMessage, OS_MESG_NOBLOCK);
                    }
                    rendering = 1;
                    g_nGraphicsDispatchTickCounter = 0;
                }
            }
            ++g_nGraphicsDispatchTickCounter;
            if (g_nScreenshotCapturePhase || pendingUpdates >= SCHEDULER_MAX_PENDING_UPDATES ||
                (menuState & SCHEDULER_WORKER_UPDATING)) {
                break;
            }
            if (!(raceState & SCHEDULER_WORKER_NEEDS_INITIALIZATION)) {
                for (i = 0; i < g_sLiveGameSave.raceSetupLocalPlayerCount; ++i) {
                    g_adRacerControlInputs[i] =
                        g_adControllerPadState[g_adActiveRaceEntrantProfiles[i]->controllerIndex];
                }
                for (; i < MAXCONTROLLERS; ++i) {
                    g_adRacerControlInputs[i].button = 0;
                    g_adRacerControlInputs[i].stickX = 0;
                    g_adRacerControlInputs[i].stickY = 0;
                    g_adRacerControlInputs[i].error = 0;
                }
            } else {
                for (i = 0; i < MAXCONTROLLERS; ++i) {
                    g_adRacerControlInputs[i] = g_adControllerPadState[i];
                }
            }
            if (!(raceState & SCHEDULER_WORKER_UPDATE_BLOCKED)) {
                osSendMesg(&g_adRaceSimulationCommandQueue, &g_nUpdateMessage, OS_MESG_NOBLOCK);
                raceState |= SCHEDULER_WORKER_UPDATING;
                ++pendingUpdates;
            }
            if (!(menuState & SCHEDULER_WORKER_UPDATE_BLOCKED)) {
                osSendMesg(&g_adMenuTaskCommandQueue, &g_nUpdateMessage, OS_MESG_NOBLOCK);
                menuState |= SCHEDULER_WORKER_UPDATING;
            }
            break;
        case GAME_EVENT_RENDER_COMPLETE:
            if (raceState & SCHEDULER_WORKER_RENDERING) {
                raceState &= ~SCHEDULER_WORKER_RENDERING;
                if (menuState & SCHEDULER_WORKER_RENDERING) {
                    osSendMesg(&g_adMenuTaskCommandQueue, &g_nRenderMessage, OS_MESG_NOBLOCK);
                    break;
                }
            } else if (menuState & SCHEDULER_WORKER_RENDERING) {
                menuState &= ~SCHEDULER_WORKER_RENDERING;
            }
            if (g_nSchedulerBlackoutRetraces) {
                RenderTopBottomScreenWipe(g_nSchedulerBlackoutRetraces * (1.0f / 15.0f));
            }
            FinishMenuDisplayList();
            rendering = 0;
            break;
        case GAME_EVENT_GRAPHICS_FRAME_AVAILABLE:
            frameAvailable = 1;
            if (g_nScreenshotCapturePhase) {
                ++g_nScreenshotCapturePhase;
            }
            break;
        case GAME_EVENT_DP_COMPLETE:
            if (!(raceState &
                  (SCHEDULER_WORKER_NEEDS_INITIALIZATION | SCHEDULER_WORKER_INITIALIZING))) {
                UpdateLensFlareOcclusionFromDepthBuffer(g_awRaceDepthBuffer);
            }
            osViSwapBuffer(((RaceWorkerGraphicsFrameCandidate *)
                                g_pDoubleBufferedGraphicsTaskMemory)[g_nGraphicsTaskBufferIndex ^ 1]
                               .framebuffer);
            osViBlack(0);
            osSendMesg(&g_adGameEventQueue, &g_nGraphicsFrameAvailableMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_SP_COMPLETE:
            if (audioYieldRequested && g_nSchedulerBlackoutRetraces < SCHEDULER_BLACKOUT_RETRACE) {
                audioYieldRequested = 0;
                if (g_pCurrentRspGraphicsTask && osSpTaskYielded(g_pCurrentRspGraphicsTask)) {
                    graphicsYielded = 1;
                } else {
                    graphicsYielded = 0;
                }
                SubmitAudioFrameAndRecycleDma(0);
                audioFramePending = 1;
                break;
            }
            if (graphicsYielded) {
                graphicsYielded = 0;
                osSpTaskLoad(g_pCurrentRspGraphicsTask);
                osSpTaskStartGo(g_pCurrentRspGraphicsTask);
            } else if (pendingFrame) {
                g_pCurrentRspGraphicsTask = SubmitGraphicsTaskFromFrame(pendingFrame, pendingBytes);
                pendingFrame = 0;
            } else {
                g_pCurrentRspGraphicsTask = 0;
            }
            if (audioFramePending) {
                audioFramePending = 0;
                BuildNextAudioFrameTask();
            }
            break;
        case GAME_EVENT_CONTROLLER_BUS_AVAILABLE:
            g_bSchedulerControllerReadEnabled = 1;
            g_bSchedulerControllerBusYieldAcknowledged = 0;
            break;
        case GAME_EVENT_CONTROLLER_READ_FINISHED:
            g_nSchedulerShutdownState = 0;
            osInvalDCache(&g_adOsControllerPifRam, sizeof(g_adOsControllerPifRam));
            osContGetReadData(g_adControllerPadState);
            osSendMesg(
                &g_adMenuTaskCommandQueue, &g_nControllerReadCompleteMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_PRE_NMI:
            g_nSchedulerBlackoutRetraces = 1;
            SetGeneralSoundEffectVolumeScale(0);
            SetMusicFadeDurations(SCHEDULER_SHUTDOWN_MUSIC_FADE, 0);
            RequestMusicStop();
            break;
        case GAME_EVENT_RACE_UPDATE_COMPLETE:
            if (!--pendingUpdates) {
                raceState &= ~SCHEDULER_WORKER_UPDATING;
            }
            break;
        case GAME_EVENT_RACE_INITIALIZED:
            raceState &= ~SCHEDULER_WORKER_INITIALIZING;
            raceState |= SCHEDULER_WORKER_SUSPENDED;
            osSendMesg(&g_adMenuTaskCommandQueue, &g_nRaceInitializedMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_MENU_UPDATE_COMPLETE:
            menuState &= ~SCHEDULER_WORKER_UPDATING;
            break;
        case GAME_EVENT_MENU_INITIALIZED:
            menuState &= ~SCHEDULER_WORKER_INITIALIZING;
            break;
        case GAME_EVENT_INITIALIZE_RACE:
            if (raceState & SCHEDULER_WORKER_NEEDS_INITIALIZATION) {
                osSendMesg(
                    &g_adRaceSimulationCommandQueue, &g_nInitializeSessionMessage, OS_MESG_NOBLOCK);
                raceState &= ~SCHEDULER_WORKER_NEEDS_INITIALIZATION;
                raceState |= SCHEDULER_WORKER_INITIALIZING;
            }
            break;
        case GAME_EVENT_RACE_NEEDS_INITIALIZATION:
            raceState |= SCHEDULER_WORKER_NEEDS_INITIALIZATION;
            break;
        case GAME_EVENT_RESUME_RACE:
            raceState &= ~SCHEDULER_WORKER_SUSPENDED;
            break;
        case GAME_EVENT_RACE_EXIT_REQUESTED:
            if (menuState & SCHEDULER_WORKER_NEEDS_INITIALIZATION) {
                osSendMesg(
                    &g_adMenuTaskCommandQueue, &g_nInitializeSessionMessage, OS_MESG_NOBLOCK);
                menuState &= ~SCHEDULER_WORKER_NEEDS_INITIALIZATION;
                menuState |= SCHEDULER_WORKER_INITIALIZING;
            }
            break;
        case GAME_EVENT_MENU_NEEDS_INITIALIZATION:
            menuState |= SCHEDULER_WORKER_NEEDS_INITIALIZATION;
            break;
        case GAME_EVENT_SCREENSHOT_COMPLETE:
            g_nScreenshotCapturePhase = 0;
            break;
        }
    }
}
