#include "taskthread.h"

void StartRaceSimulationThread(OSMesgQueue *replyQueue) {
    osCreateMesgQueue(&g_adRaceSimulationCommandQueue,
                      g_apRaceSimulationCommandMessages,
                      TASK_THREAD_MESSAGE_CAPACITY);
    g_adRaceSimulationThreadContext.replyQueue = replyQueue;
    g_adRaceSimulationThreadContext.commandQueue = &g_adRaceSimulationCommandQueue;
    osCreateThread(&g_adRaceSimulationThread,
                   RACE_SIMULATION_THREAD_ID,
                   RunRaceSimulationWorkerThread,
                   &g_adRaceSimulationThreadContext,
                   g_abRaceSimulationThreadStackEnd,
                   RACE_SIMULATION_THREAD_PRIORITY);
    osStartThread(&g_adRaceSimulationThread);
}

void StartMenuTaskThread(OSMesgQueue *replyQueue) {
    osCreateMesgQueue(
        &g_adMenuTaskCommandQueue, g_apMenuTaskCommandMessages, TASK_THREAD_MESSAGE_CAPACITY);
    g_adMenuTaskThreadContext.replyQueue = replyQueue;
    g_adMenuTaskThreadContext.commandQueue = &g_adMenuTaskCommandQueue;
    osCreateThread(&g_adMenuTaskThread,
                   MENU_TASK_THREAD_ID,
                   MenuTaskThreadMain,
                   &g_adMenuTaskThreadContext,
                   g_abMenuTaskThreadStackEnd,
                   MENU_TASK_THREAD_PRIORITY);
    osStartThread(&g_adMenuTaskThread);
}
