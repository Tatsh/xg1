#include "n64/frontend/menuworker.h"

#include "n64/frontend/menustack.h"

void MenuTaskThreadMain(void *argument) {
    s32 phase = MENU_WORKER_INACTIVE;
    s32 fade = 0;
    s32 renderedFrames = 0;
    OSMesgQueue *replyQueue;
    OSMesgQueue *commandQueue;
    OSMesg message;
    s32 index;

    replyQueue = ((TaskThreadContext *)argument)->replyQueue;
    commandQueue = ((TaskThreadContext *)argument)->commandQueue;
    for (;;) {
        osRecvMesg(commandQueue, &message, OS_MESG_BLOCK);
        switch (((GameEventMessageHeader *)message)->type) {
        case GAME_EVENT_INITIALIZE_SESSION:
            InitializeMenuSceneState();
            if (phase) {
                phase = MENU_WORKER_FADE_OUT;
            } else {
                InitializeMenuResources(1);
                phase = MENU_WORKER_ACTIVE;
            }
            fade = 0;
            osSendMesg(replyQueue, &g_nMenuInitializedMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_UPDATE:
            g_nMenuWorkerFrameCounter++;
            if (g_nFrontendExitVisualState) {
                g_nFrontendExitVisualProgressFixed16 += MENU_WORKER_VISUAL_STEP;
                if ((u32)g_nFrontendExitVisualProgressFixed16 > MENU_WORKER_FADE_FULL) {
                    g_nFrontendExitVisualProgressFixed16 = MENU_WORKER_FADE_FULL;
                }
            }
            switch (phase) {
            case MENU_WORKER_FADE_OUT:
                fade += MENU_WORKER_FADE_OUT_STEP;
                if (fade >= MENU_WORKER_FADE_FULL) {
                    fade = MENU_WORKER_FADE_FULL;
                    phase = MENU_WORKER_DRAIN_RENDERS;
                    renderedFrames = 0;
                    osSendMesg(replyQueue, &g_nRaceNeedsInitializationMessage, OS_MESG_NOBLOCK);
                    g_dwRacerInputOptions = 0;
                } else if (!g_nPauseFrontendTransitionRequested && !g_nPauseRestartRequested) {
                    SetGeneralSoundEffectVolumeScale((f32)g_nConfiguredSoundEffectVolume *
                                                     (MENU_WORKER_FADE_FULL - fade) *
                                                     MENU_WORKER_FIXED16_SCALE);
                }
                break;
            case MENU_WORKER_DRAIN_RENDERS:
                if (renderedFrames >= MENU_WORKER_DRAIN_FRAME_COUNT) {
                    phase = MENU_WORKER_ACTIVE;
                    RequestStopAllSoundEffects();
                    SetGeneralSoundEffectVolumeScale(g_nConfiguredSoundEffectVolume);
                    InitializeMenuResources(0);
                }
                break;
            case MENU_WORKER_ACTIVE:
                if (!UpdateMenuScreenStack()) {
                    osSendMesg(replyQueue, &g_nInitializeRaceMessage, OS_MESG_NOBLOCK);
                    phase = MENU_WORKER_WAIT_RACE;
                    if (!g_nFrontendRaceSettingsOverride) {
                        SetMusicFadeDurations(MENU_WORKER_MUSIC_STOP_TICKS, 0);
                        RequestMusicStop();
                    }
                } else if (fade > 0) {
                    fade -= MENU_WORKER_FADE_IN_STEP;
                    if (fade < 0) {
                        fade = 0;
                    }
                }
                if (g_nFrontendExitVisualState == MENU_WORKER_VISUAL_CLOSE_SCREENS) {
                    g_nFrontendExitVisualState = MENU_WORKER_VISUAL_SCREENS_CLOSING;
                    for (index = GetMenuScreenCount() - 1; index >= 0; index--) {
                        RequestMenuScreenClose(GetMenuScreenAtIndex(index, 0));
                    }
                }
                break;
            case MENU_WORKER_WAIT_RACE:
            case MENU_WORKER_RACE_READY:
                if ((u32)g_nFrontendExitVisualProgressFixed16 < MENU_WORKER_FADE_FULL) {
                    break;
                }
                if (phase == MENU_WORKER_RACE_READY) {
                    osSendMesg(replyQueue, &g_nResumeRaceMessage, OS_MESG_NOBLOCK);
                    phase = MENU_WORKER_FADE_IN;
                    g_nFrontendExitVisualState = 0;
                    g_nClearDepthBufferAtFrameStart = 1;
                    fade = MENU_WORKER_FADE_FULL;
                    if (!g_nFrontendRaceSettingsOverride) {
                        SetMusicFadeDurations(0, 0);
                        SetMusicMasterVolume(g_sLiveGameSave.musicVolume);
                        if (g_sLiveGameSave.musicVolume > 0) {
                            if (g_sLiveGameSave.selectedTrackIndex <
                                    MENU_WORKER_MUSIC_TRACK_LIMIT &&
                                g_sLiveGameSave.raceSetupLocalPlayerCount <
                                    MENU_WORKER_MUSIC_PLAYER_LIMIT) {
                                RequestMusicTrack(g_sLiveGameSave.selectedTrackIndex + 1);
                            } else {
                                RequestMusicTrack(MENU_WORKER_MULTIPLAYER_MUSIC_TRACK);
                            }
                        } else {
                            RequestMusicStop();
                        }
                    }
                }
                break;
            case MENU_WORKER_FADE_IN:
                fade -= MENU_WORKER_FADE_IN_STEP;
                if (fade <= 0) {
                    fade = 0;
                    phase = MENU_WORKER_AWAIT_INITIALIZATION;
                    osSendMesg(replyQueue, &g_nMenuNeedsInitializationMessage, OS_MESG_NOBLOCK);
                }
                break;
            }
            osSendMesg(replyQueue, &g_nMenuUpdateCompleteMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_RENDER:
            RenderMenuTransitionFrame(phase, fade);
            renderedFrames++;
            osSendMesg(replyQueue, &g_nRenderCompleteMessage, OS_MESG_NOBLOCK);
            break;
        case GAME_EVENT_RACE_INITIALIZED:
            phase = MENU_WORKER_RACE_READY;
            break;
        case GAME_EVENT_CONTROLLER_INPUT_READY:
            UpdateControllerRumbleMotors(g_nSchedulerBlackoutRetraces != 0);
            osSendMesg(replyQueue, &g_nControllerBusAvailableMessage, OS_MESG_NOBLOCK);
            break;
        }
    }
}
