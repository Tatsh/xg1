#include "n64/runtime/mainthread.h"

#include "n64/input/rumbleupdate.h"
#include "n64/runtime/bootstrap.h"
#include "n64/runtime/gamescheduler.h"
#include "n64/runtime/hooks.h"

void RunMainGameStateThread(void *argument) {
    void *heap;

    osCreateMesgQueue(&g_adPiDmaCompletionQueue, g_apPiDmaMessages, TASK_THREAD_MESSAGE_CAPACITY);
    heap = g_pHeapResetBase;
    if (heap == 0) {
        heap = g_abDefaultWorkHeap;
    }
    g_pWorkHeapCursor = heap;
    g_nSelectedControllerPort = InitializeControllersAndFindConnectedPort();
    g_dwSerialInterruptMessage = GAME_EVENT_CONTROLLER_READ_FINISHED;
    g_dwSpCompleteMessage = GAME_EVENT_SP_COMPLETE;
    g_dwDpCompleteMessage = GAME_EVENT_DP_COMPLETE;
    g_dwVideoRetraceMessage = GAME_EVENT_RETRACE;
    g_dwUnboundMainEventMessage = MAIN_THREAD_UNBOUND_EVENT;
    g_dwAudioInterruptMessage = MAIN_THREAD_AUDIO_EVENT;
    g_dwPreNmiMessage = GAME_EVENT_PRE_NMI;
    g_nRenderCompleteMessage = GAME_EVENT_RENDER_COMPLETE;
    g_nGraphicsFrameAvailableMessage = GAME_EVENT_GRAPHICS_FRAME_AVAILABLE;
    g_nRaceUpdateCompleteMessage = GAME_EVENT_RACE_UPDATE_COMPLETE;
    g_nRaceInitializedMessage = GAME_EVENT_RACE_INITIALIZED;
    g_nScreenshotCompleteMessage = GAME_EVENT_SCREENSHOT_COMPLETE;
    g_nMenuUpdateCompleteMessage = GAME_EVENT_MENU_UPDATE_COMPLETE;
    g_nMenuInitializedMessage = GAME_EVENT_MENU_INITIALIZED;
    g_nInitializeRaceMessage = GAME_EVENT_INITIALIZE_RACE;
    g_nRaceNeedsInitializationMessage = GAME_EVENT_RACE_NEEDS_INITIALIZATION;
    g_nResumeRaceMessage = GAME_EVENT_RESUME_RACE;
    g_nExportScreenshotMessage = GAME_EVENT_EXPORT_SCREENSHOT;
    g_nRaceExitRequestedMessage = GAME_EVENT_RACE_EXIT_REQUESTED;
    g_nMenuNeedsInitializationMessage = GAME_EVENT_MENU_NEEDS_INITIALIZATION;
    g_nControllerReadRequestMessage = GAME_EVENT_CONTROLLER_READ_REQUEST;
    osCreateMesgQueue(&g_adGameEventQueue, g_apMainEventMessages, TASK_THREAD_MESSAGE_CAPACITY);
    osSetEventMesg(OS_EVENT_SP, &g_adGameEventQueue, &g_dwSpCompleteMessage);
    osSetEventMesg(OS_EVENT_DP, &g_adGameEventQueue, &g_dwDpCompleteMessage);
    osSetEventMesg(OS_EVENT_AI, &g_adGameEventQueue, &g_dwAudioInterruptMessage);
    osSetEventMesg(OS_EVENT_PRENMI, &g_adGameEventQueue, &g_dwPreNmiMessage);
    osViSetEvent(&g_adGameEventQueue, &g_dwVideoRetraceMessage, MAIN_THREAD_RETRACE_INTERVAL);
    osCreateMesgQueue(&g_adSerialEventQueue, g_apSerialEventMessages, TASK_THREAD_MESSAGE_CAPACITY);
    osSetEventMesg(OS_EVENT_SI, &g_adSerialEventQueue, &g_dwSerialInterruptMessage);
    osCreateThread(&g_adSerialRelayThread,
                   MAIN_THREAD_RELAY_ID,
                   RunSerialEventRelayThread,
                   0,
                   g_abSerialRelayThreadStackEnd,
                   MAIN_THREAD_RELAY_PRIORITY);
    osStartThread(&g_adSerialRelayThread);
    g_anMainThreadInitialWords[2] = 2;
    g_anMainThreadInitialWords[3] = 3;
    g_anMainThreadInitialWords[6] = 2;
    g_anMainThreadInitialWords[0] = 0;
    g_anMainThreadInitialWords[1] = 1;
    g_anMainThreadInitialWords[4] = 0;
    g_anMainThreadInitialWords[5] = 1;
    g_anMainThreadInitialWords[7] = 3;
    g_anMainThreadInitialWords[8] = 0;
    g_anMainThreadInitialWords[9] = 1;
    for (;;) {
        switch (g_nMainGameState) {
        case MAIN_THREAD_ADVANCE:
            g_nMainGameState++;
            break;
        case MAIN_THREAD_FIRST_HOOK:
            SkipFirstMainStateDispatchHook(argument);
            break;
        case MAIN_THREAD_SECOND_HOOK:
            SkipSecondMainStateDispatchHook(argument);
            break;
        case MAIN_THREAD_THIRD_HOOK:
            SkipThirdMainStateDispatchHook(argument);
            break;
        case MAIN_THREAD_SCHEDULER:
            RunGameTaskScheduler(argument);
            break;
        default:
            g_nMainGameState = MAIN_THREAD_ADVANCE;
            break;
        }
    }
}
